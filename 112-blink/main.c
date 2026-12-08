#include "pico/stdlib.h"
#include "hardware/gpio.h"

#if defined(PICO_CYW43_SUPPORTED) && PICO_CYW43_SUPPORTED
#include "pico/cyw43_arch.h"
#else
const uint LED_PIN = 25;
#endif

int main(void)
{
#if defined(PICO_CYW43_SUPPORTED) && PICO_CYW43_SUPPORTED
    if (cyw43_arch_init() != 0) {
        return 1;
    }
#else
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
#endif

    while (1) {
#if defined(PICO_CYW43_SUPPORTED) && PICO_CYW43_SUPPORTED
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
#else
        gpio_put(LED_PIN, 1);
#endif
        sleep_ms(250);
#if defined(PICO_CYW43_SUPPORTED) && PICO_CYW43_SUPPORTED
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
#else
        gpio_put(LED_PIN, 0);
#endif
        sleep_ms(1000);
    }
}
