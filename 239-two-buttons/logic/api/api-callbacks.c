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

    for (unsigned i = 0; i < PLATFORM_BUTTON_COUNT; ++i)
        printf("button %u: %s, presses %u\n", i + 1, button_task_is_pressed((platform_button_t)i) ? "pressed" : "released", (unsigned)button_task_get_press_count((platform_button_t)i));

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

const api_command_t commands[] = {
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
};
const size_t command_count = sizeof(commands) / sizeof(commands[0]);
