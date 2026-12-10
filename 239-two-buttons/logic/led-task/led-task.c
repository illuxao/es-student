#include "led-task/led-task.h"
#include "platform/platform.h"
#include "systime/systime.h"
static led_state_t state;
static uint32_t period_ms;
static uint64_t last_us;
static bool level;
void led_task_set_state(led_state_t next)
{
    state = next;
    last_us = systime_us();
    switch (state) {
        case LED_STATE_OFF: level = false; break;
        case LED_STATE_ON: level = true; break;
        case LED_STATE_BLINK: level = true; break;
    }
    platform_led_set(level);
}
void led_task_init(void) { period_ms = 1000; led_task_set_state(LED_STATE_BLINK); }
void led_task_handle(void)
{
    switch (state) {
        case LED_STATE_BLINK:
            if (systime_period_elapsed(&last_us, (uint64_t)period_ms * 1000 / 2)) {
                level = !level;
                platform_led_set(level);
            }
            break;
        default: break;
    }
}
void led_task_next_state(void) { led_task_set_state((led_state_t)((state + 1) % 3)); }
void led_task_blink(void) { led_task_set_state(LED_STATE_BLINK); }
bool led_task_set_period_ms(uint32_t value)
{
    if (!value) return false;
    period_ms = value;
    last_us = systime_us();
    return true;
}
uint32_t led_task_get_period_ms(void) { return period_ms; }
led_state_t led_task_get_state(void) { return state; }

void led_task_next_period(void)
{
    led_task_set_period_ms(period_ms == 250 ? 500 : period_ms == 500 ? 1000 : 250);
}
