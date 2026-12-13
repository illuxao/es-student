#include "api/api-commands.h"
#include "api/api.h"
#include "firmware.h"
#include "device/device.h"
#include "systime/systime.h"
#include "profiling/profiling.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
static bool parse_uint32(const char *text, uint32_t *value)
{
    if (!text || !*text) return false;
    for (const char *p = text; *p; ++p) if (*p < '0' || *p > '9') return false;
    errno = 0;
    char *end;
    unsigned long result = strtoul(text, &end, 10);
    if (errno == ERANGE || *end || result > UINT32_MAX) return false;
    *value = (uint32_t)result; return true;
}
static void cmd_info(const command_t *command)
{
    (void)command;
    device_info_t info; device_get_info(&info);
    printf("name: %s\nversion: %s\nproject: %s\nrepo: %s\n", FIRMWARE_NAME, FIRMWARE_VERSION, FIRMWARE_PROJECT, FIRMWARE_REPO);
    printf("board: %s\nserial: %s\n", info.board, info.serial);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n", (unsigned)info.manufacturer, (unsigned)info.part, (unsigned)info.revision);
    printf("pico-sdk: %s\n", info.sdk_version);
}
static void cmd_uptime(const command_t *command) { (void)command; printf("uptime: %llu ms\n", (unsigned long long)systime_ms()); }
static void print_led(void)
{
    static const char *const names[] = { "off", "on", "blink" };
    printf("led: %s, period %u ms\n", names[led_task_get_state()], (unsigned)led_task_get_period_ms());
}
static void cmd_led_enable(const command_t *command) { (void)command; led_task_set_state(LED_STATE_ON); print_led(); }
static void cmd_led_disable(const command_t *command) { (void)command; led_task_set_state(LED_STATE_OFF); print_led(); }
static void cmd_led_blink(const command_t *command) { (void)command; led_task_set_state(LED_STATE_BLINK); print_led(); }
static void cmd_led_period(const command_t *command)
{
    uint32_t value;
    if (command->argc != 1 || !parse_uint32(command->argv[0], &value)) { puts("error: usage led_period <period_ms>"); return; }
    if (!led_task_set_period_ms(value)) { puts("error: period_ms must be greater than 0"); return; }
    print_led();
}
static void cmd_button(const command_t *command)
{
    (void)command;

    printf("button: %s, presses %u\n", button_task_is_pressed() ? "pressed" : "released", (unsigned)button_task_get_press_count());

}
static void cmd_pi_start(const command_t *command)
{
    uint32_t terms = 1000000;
    if (command->argc > 1 || (command->argc == 1 && !parse_uint32(command->argv[0], &terms))) { puts("error: usage pi_start [<terms>]"); return; }
    if (!terms) { puts("error: terms must be greater than 0"); return; }
    if (!pi_task_start(terms)) { puts("error: pi is busy"); return; }
    printf("pi: started, %u terms\n", (unsigned)terms);
}
static void cmd_pi(const command_t *command)
{
    (void)command;
    switch (pi_task_get_state()) {
        case PI_STATE_IDLE: puts("pi: not started"); break;
        case PI_STATE_RUN: puts("pi: running"); break;
        case PI_STATE_DONE: printf("pi: %.9f in %llu ms\n", pi_task_get_result(), (unsigned long long)pi_task_get_elapsed_ms()); break;
    }
}
static void cmd_profiling(const command_t *command)
{
    (void)command;
#if PROFILING_ENABLED
    for (unsigned i = 0; i < PROFILING_STOPWATCH_COUNT; ++i) {
        profiling_result_t r;
        if (profiling_get(i, &r)) printf("%-10s count %llu mean %.2f us max %llu us\n", r.name,
            (unsigned long long)r.count, r.count ? (double)r.total_us / r.count : 0.0, (unsigned long long)r.max_us);
    }
#else
    puts("profiling is disabled in this build");
#endif
}
static void cmd_profiling_reset(const command_t *command) { (void)command; profiling_reset(); puts("profiling reset"); }

#include "platform/platform.h"
#include "telemetry-task/telemetry-task.h"
static void cmd_get_voltage(const command_t *command) { (void)command; if(platform_adc_busy()){ puts("error: adc busy"); return; } printf("voltage: %.3f V\n", (double)platform_voltage_read()); }
static void cmd_get_temp(const command_t *command) { (void)command; if(platform_adc_busy()){ puts("error: adc busy"); return; } printf("temp: %.1f C\n", (double)platform_temp_read()); }
static void cmd_charge_on(const command_t *command) { (void)command; platform_charge_set(true); puts("charge: on"); }
static void cmd_charge_off(const command_t *command) { (void)command; platform_charge_set(false); puts("charge: off"); }
static void cmd_tm_start(const command_t *command)
{
    uint32_t period = 100;
    if (command->argc > 1 || (command->argc == 1 && !parse_uint32(command->argv[0], &period))) { puts("error: usage tm_start [<period_ms>]"); return; }
    if (platform_adc_busy()) { puts("error: adc busy"); return; }
    if (!telemetry_task_start(period)) { puts("error: period_ms must be at least 10"); return; }
    printf("telemetry: started, period %u ms\n", (unsigned)period);
}
static void cmd_tm_stop(const command_t *command) { (void)command; telemetry_task_stop(); puts("telemetry: stopped"); }
void api_print_telemetry(const telemetry_record_t *record)
{
    printf("tm: %llu %.3f %.1f\n", (unsigned long long)record->time_us, (double)record->voltage_v, (double)record->temp_c);
}

#include "block-task/block-task.h"
#include "stream-task/stream-task.h"
#include <math.h>
#define STREAM_BLINK_PERIOD_MS 250
#define MIC_DEFAULT_WINDOW_MS 100

static bool acquisition_busy(void)
{
    return platform_adc_busy() || telemetry_task_get_state()==TELEMETRY_STATE_RUN;
}
static bool one_number(const command_t *c, uint32_t *n, const char *usage)
{
    if (c->argc==1 && parse_uint32(c->argv[0],n)) return true;
    printf("error: usage %s\n",usage); return false;
}
static void cmd_timer_blink_start(const command_t *c)
{
    uint32_t n;
    if (!one_number(c,&n,"timer_blink_start <period_ms>")) return;
    if (n<10 || n>60000) { puts("error: period_ms must be 10..60000"); return; }
    led_task_set_state(LED_STATE_OFF);
    if (!platform_blink_start(n)) { puts("error: timer unavailable"); return; }
    printf("timer_blink: started, period %u ms\n",(unsigned)n);
}
static void cmd_timer_blink_stop(const command_t *c)
{
    (void)c;
    printf("timer_blink: stopped, %u toggles\n",(unsigned)platform_blink_stop());
}
static void cmd_cap_start(const command_t *c)
{
    uint32_t n,period;
    if (c->argc!=2 || !parse_uint32(c->argv[0],&n) || !parse_uint32(c->argv[1],&period)) {
        puts("error: usage cap_start <N> <period_us>"); return;
    }
    if (!n || n>PLATFORM_CAPTURE_MAX || period<10) { puts("error: N must be 1..2000, period_us at least 10"); return; }
    if (acquisition_busy() || !platform_capture_start(n,period)) { puts("error: adc busy"); return; }
    printf("capture: started, %u samples, period %u us\n",(unsigned)n,(unsigned)period);
}
static void cmd_cap_dump(const command_t *c)
{
    (void)c;
    if (!platform_capture_done()) { puts("error: no capture"); return; }
    platform_capture_t r; platform_capture_get(&r);
    printf("capture: %u samples, period %u us, interval %u..%u us, handler %.1f %%\n",
        (unsigned)r.count,(unsigned)r.period_us,(unsigned)r.min_interval_us,(unsigned)r.max_interval_us,(double)r.handler_percent);
    for (uint32_t i=0;i<r.count;++i) {
        if (i%16==0) printf("cap:");
        printf(" %u",(unsigned)r.samples[i]);
        if (i%16==15 || i+1==r.count) putchar('\n');
    }
}
static void print_dma_cap(const uint16_t *data,uint32_t n,uint32_t us)
{
    uint32_t sum=0; uint16_t lo=4095,hi=0;
    for (uint32_t i=0;i<n;++i) { sum+=data[i]; if(data[i]<lo)lo=data[i]; if(data[i]>hi)hi=data[i]; }
    printf("dma_cap: %u samples in %u us, expected %u us, min %u max %u mean %.1f\n",
        (unsigned)n,(unsigned)us,(unsigned)((uint64_t)n*1000000/PLATFORM_SAMPLE_RATE_HZ),
        (unsigned)lo,(unsigned)hi,(double)sum/n);
}
static void start_block(uint32_t n,block_task_callback_t cb)
{
    if (acquisition_busy() || !block_task_start(n,cb)) puts("error: adc busy");
}
static void cmd_dma_cap(const command_t *c)
{
    uint32_t n;
    if (!one_number(c,&n,"dma_cap <N>")) return;
    if (!n || n>PLATFORM_BLOCK_MAX) { puts("error: N must be 1..8192"); return; }
    start_block(n,print_dma_cap);
}
void api_send_frame(const stream_header_t *header,const uint8_t *data,uint32_t bytes)
{
    platform_write(header,sizeof(*header));
    platform_write(data,bytes);
}
static void cmd_stream_start(const command_t *c)
{
    uint32_t bits=16;
    if (c->argc>1 || (c->argc==1 && !parse_uint32(c->argv[0],&bits)) || (bits!=8 && bits!=16)) {
        puts("error: usage stream_start [8|16]"); return;
    }
    if (acquisition_busy() || !stream_task_start((uint8_t)bits)) { puts("error: adc busy"); return; }
    printf("stream: started, 44100 Hz, %u bit\n",(unsigned)bits);
    led_task_set_state(LED_STATE_OFF);
    platform_blink_start(STREAM_BLINK_PERIOD_MS);
}
static void cmd_stream_stop(const command_t *c)
{
    (void)c;
    if (stream_task_get_state()==STREAM_STATE_RUN) { stream_task_stop(); platform_blink_stop(); }
    printf("stream: stopped, %u frames, %u samples, %u overruns\n",
        (unsigned)stream_task_get_frames(),(unsigned)stream_task_get_samples(),(unsigned)stream_task_get_overruns());
}
static void cmd_generate_tone(const command_t *c)
{
    uint32_t n;
    if (!one_number(c,&n,"generate_tone <Hz>")) return;
    if (!platform_tone_set(n)) { puts("error: Hz must be 0 or 20..20000"); return; }
    if (n) printf("tone: %u Hz\n",(unsigned)n); else puts("tone: off");
}
static void cmd_wdt_enable(const command_t *c)
{
    uint32_t n;
    if (!one_number(c,&n,"wdt_enable <timeout_ms>")) return;
    if (!platform_watchdog_enable(n)) { puts("error: timeout_ms must be 1..8388"); return; }
    printf("wdt: enabled, timeout %u ms\n",(unsigned)n);
}
static void cmd_reset_reason(const command_t *c)
{
    (void)c; uint32_t n; bool watchdog=platform_watchdog_caused_reset(&n);
    printf("reset: %s, restarts %u\n",watchdog ? "watchdog":"other",(unsigned)n);
}
static void cmd_hang(const command_t *c)
{
    (void)c; puts("hang: superloop stopped");
    // Deliberate fault injection for the watchdog exercise; IRQs remain enabled.
    while (1) { }
}
static void mic_statistics(const uint16_t *data,uint32_t n,float *mean,float *rms,float *peak)
{
    uint32_t sum=0,largest=0; uint64_t squares=0;
    for(uint32_t i=0;i<n;++i)sum+=data[i];
    int32_t center=(int32_t)(sum/n);
    for(uint32_t i=0;i<n;++i) {
        int32_t d=(int32_t)data[i]-center;
        uint32_t mag=(uint32_t)(d<0 ? -d:d);
        squares+=(uint64_t)(d*d); if(mag>largest)largest=mag;
    }
    *mean=(float)sum/n; *rms=sqrtf((float)squares/n); *peak=(float)largest;
}
static void print_mic_bias(const uint16_t *data,uint32_t n,uint32_t us)
{
    (void)us; uint32_t sum=0; for(uint32_t i=0;i<n;++i)sum+=data[i];
    printf("mic: bias %.3f V\n",(double)platform_adc_volts((float)sum/n));
}
static void print_mic_level(const uint16_t *data,uint32_t n,uint32_t us)
{
    (void)us; float mean,rms,peak; mic_statistics(data,n,&mean,&rms,&peak);
    printf("mic: level %.1f mV rms, peak %.1f mV, %u ms\n",
        (double)(platform_adc_volts(rms)*1000),(double)(platform_adc_volts(peak)*1000),
        (unsigned)(((uint64_t)n*1000+PLATFORM_SAMPLE_RATE_HZ/2)/PLATFORM_SAMPLE_RATE_HZ));
}
static void cmd_mic_bias(const command_t *c)
{
    (void)c; start_block(PLATFORM_SAMPLE_RATE_HZ*MIC_DEFAULT_WINDOW_MS/1000,print_mic_bias);
}
static void cmd_mic_level(const command_t *c)
{
    uint32_t ms=MIC_DEFAULT_WINDOW_MS;
    if(c->argc>1 || (c->argc==1 && !parse_uint32(c->argv[0],&ms))) { puts("error: usage mic_level [<ms>]"); return; }
    uint64_t n=(uint64_t)ms*PLATFORM_SAMPLE_RATE_HZ/1000;
    if(!ms || ms>185 || !n || n>PLATFORM_BLOCK_MAX) { puts("error: ms must be 1..185"); return; }
    start_block((uint32_t)n,print_mic_level);
}

const api_command_t commands[] = {
    { "timer_blink_start", "timer_blink_start", cmd_timer_blink_start },
    { "timer_blink_stop", "timer_blink_stop", cmd_timer_blink_stop },
    { "cap_start", "cap_start", cmd_cap_start },
    { "cap_dump", "cap_dump", cmd_cap_dump },
    { "dma_cap", "dma_cap", cmd_dma_cap },
    { "stream_start", "stream_start", cmd_stream_start },
    { "stream_stop", "stream_stop", cmd_stream_stop },
    { "generate_tone", "generate_tone", cmd_generate_tone },
    { "wdt_enable", "wdt_enable", cmd_wdt_enable },
    { "hang", "hang", cmd_hang },
    { "reset_reason", "reset_reason", cmd_reset_reason },
    { "mic_bias", "mic_bias", cmd_mic_bias },
    { "mic_level", "mic_level", cmd_mic_level },

    { "info", "info", cmd_info },
    { "uptime", "uptime", cmd_uptime },
    { "led_enable", "led enable", cmd_led_enable },
    { "led_disable", "led disable", cmd_led_disable },
    { "led_blink", "led blink", cmd_led_blink },
    { "led_period", "led period", cmd_led_period },
    { "button", "button", cmd_button },
    { "pi_start", "pi start", cmd_pi_start },
    { "pi", "pi", cmd_pi },
    { "profiling", "profiling", cmd_profiling },
    { "profiling_reset", "profiling reset", cmd_profiling_reset },
    { "get_voltage", "get voltage", cmd_get_voltage },
    { "get_temp", "get temp", cmd_get_temp },
    { "tm_start", "tm start", cmd_tm_start },
    { "tm_stop", "tm stop", cmd_tm_stop },
    { "charge_on", "charge on", cmd_charge_on },
    { "charge_off", "charge off", cmd_charge_off },
};
const size_t command_count = sizeof(commands) / sizeof(commands[0]);
