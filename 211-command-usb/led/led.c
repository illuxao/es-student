#include "led.h"
#include "hardware/gpio.h"

// Pico W uses an external LED on GP14; GP25 belongs to the radio.
#ifdef CYW43_WL_GPIO_LED_PIN
const uint LED_PIN = 14;
#else
const uint LED_PIN = 25;
#endif

static bool led_state = false;
void led_init(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    led_set(false);
}
void led_set(bool on)
{
    led_state = on;
    gpio_put(LED_PIN, led_state);
}
void led_toggle(void)
{
    led_set(!led_state);
}
bool led_is_on(void)
{
    return led_state;
}

uint led_pin(void) { return LED_PIN; }
