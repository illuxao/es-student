#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "hardware/regs/addressmap.h"
#include "hardware/regs/sio.h"

// Pico W uses an external LED on GP14; GP25 belongs to the radio.
#ifdef CYW43_WL_GPIO_LED_PIN
const uint LED_PIN = 14;
#else
const uint LED_PIN = 25;
#endif

int main(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    volatile uint32_t *const out_set = (volatile uint32_t *)(SIO_BASE + SIO_GPIO_OUT_SET_OFFSET);
    volatile uint32_t *const out_clear = (volatile uint32_t *)(SIO_BASE + SIO_GPIO_OUT_CLR_OFFSET);
    while (1) {
        *out_set = 1u << LED_PIN;
        sleep_ms(250);
        *out_clear = 1u << LED_PIN;
        sleep_ms(1000);
    }
}
