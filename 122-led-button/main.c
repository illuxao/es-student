#include "pico/stdlib.h"
#include "hardware/gpio.h"

// Pico W uses an external LED on GP14; GP25 belongs to the radio.
#ifdef CYW43_WL_GPIO_LED_PIN
const uint LED_PIN = 14;
#else
const uint LED_PIN = 25;
#endif
const uint BUTTON_PIN = 15;


int main(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, false);
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);
    bool led = false;
    bool previous = false;
    while (1) {
        bool current = gpio_get(BUTTON_PIN);
        if (previous == true && current == false) {
            led = !led;
            gpio_put(LED_PIN, led);
        }
        previous = current;
    }
}
