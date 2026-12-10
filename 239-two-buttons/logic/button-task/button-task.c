#include "button-task/button-task.h"
#include "platform/platform.h"
#include "systime/systime.h"
#include <stddef.h>
#define DEBOUNCE_US (20 * 1000)
typedef enum { RELEASED, PRESS_PENDING, PRESSED, RELEASE_PENDING } button_state_t;
typedef struct {
    button_state_t state;
    uint64_t changed_ms, pressed_ms;
    uint32_t presses;
    bool long_sent;
    button_task_callback_t on_press, on_long_press;
} button_t;

#define LONG_PRESS_MS 1000
static button_t buttons[PLATFORM_BUTTON_COUNT];
void button_task_init(platform_button_t n, button_task_callback_t on_press, button_task_callback_t on_long_press)
{
    buttons[n] = (button_t){ .state = RELEASED, .on_press = on_press, .on_long_press = on_long_press };
}
bool button_task_is_pressed(platform_button_t n)
{
    return buttons[n].state == PRESSED || buttons[n].state == RELEASE_PENDING;
}
uint32_t button_task_get_press_count(platform_button_t n) { return buttons[n].presses; }

static void handle_button(button_t *b, bool raw)
{
    uint64_t now = systime_ms();
    switch (b->state) {
    case RELEASED:
        if (raw) { b->state = PRESS_PENDING; b->changed_ms = now; }
        break;
    case PRESS_PENDING:
        if (!raw) b->state = RELEASED;
        else if ((now - b->changed_ms) * 1000 >= DEBOUNCE_US) {
            b->state = PRESSED; b->pressed_ms = now; ++b->presses; b->long_sent = false;
            if (!b->on_long_press && b->on_press) b->on_press();
        }
        break;
    case PRESSED:
        if (!raw) { b->state = RELEASE_PENDING; b->changed_ms = now; }

        if (b->on_long_press && !b->long_sent && now - b->pressed_ms >= LONG_PRESS_MS) {
            b->long_sent = true; b->on_long_press();
        }

        break;
    case RELEASE_PENDING:
        if (raw) b->state = PRESSED;
        else if ((now - b->changed_ms) * 1000 >= DEBOUNCE_US) {
            b->state = RELEASED;
            if (b->on_long_press && !b->long_sent && b->on_press) b->on_press();
        }
        break;
    }
}
void button_task_handle(void)
{

    for (unsigned n = 0; n < PLATFORM_BUTTON_COUNT; ++n)
        handle_button(&buttons[n], platform_button_read((platform_button_t)n));
}
