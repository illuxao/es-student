#include "platform/platform.h"
#include "pico/stdlib.h"
#ifdef CYW43_WL_GPIO_LED_PIN
#define LED_PIN 14
#else
#define LED_PIN 25
#endif
#define BUTTON_PIN 15
#define BUTTON_PERIOD_PIN 16

void platform_init(void)
{
    stdio_init_all();
    gpio_init(LED_PIN);
    gpio_put(LED_PIN, false);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_init(BUTTON_PERIOD_PIN);
    gpio_set_dir(BUTTON_PERIOD_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PERIOD_PIN);

}
void platform_led_set(bool on) { gpio_put(LED_PIN, on); }

bool platform_button_read(platform_button_t button)
{
    return !gpio_get(button == PLATFORM_BUTTON_LED ? BUTTON_PIN : BUTTON_PERIOD_PIN);
}
