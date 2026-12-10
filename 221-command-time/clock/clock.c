#include "clock.h"
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/regs/clocks.h"
#include "log.h"
void clk_info(void)
{
    puts("clock       configured kHz measured kHz");
    printf("clk_ref %u %u\n", (unsigned)(clock_get_hz(clk_ref) / 1000), (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_REF));
    printf("clk_sys %u %u\n", (unsigned)(clock_get_hz(clk_sys) / 1000), (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_SYS));
    printf("clk_peri %u %u\n", (unsigned)(clock_get_hz(clk_peri) / 1000), (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_PERI));
    printf("clk_usb %u %u\n", (unsigned)(clock_get_hz(clk_usb) / 1000), (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_USB));
    printf("clk_adc %u %u\n", (unsigned)(clock_get_hz(clk_adc) / 1000), (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_ADC));

    printf("rosc - %u\n", (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_ROSC_CLKSRC));
}
void uptime(void) { printf("uptime: %llu ms\n", (unsigned long long)(time_us_64() / 1000)); }
const uint32_t CLK_SYS_LOW_KHZ = 62500;
// set_sys_clock_khz -> set_sys_clock_pll switches clk_peri to PLL_USB (48 MHz)
// when PICO_CLOCK_ADJUST_PERI_CLOCK_WITH_SYS_CLOCK is 0, the SDK default.
static void clk_sys_set(uint32_t khz)
{
    if (set_sys_clock_khz(khz, false)) LOG_INF("clk_sys %u kHz\n", (unsigned)khz);
    else LOG_ERR("clk_sys %u kHz is not set\n", (unsigned)khz);
}
void clk_sys_low(void) { clk_sys_set(CLK_SYS_LOW_KHZ); }
void clk_sys_default(void) { clk_sys_set(SYS_CLK_KHZ); }
