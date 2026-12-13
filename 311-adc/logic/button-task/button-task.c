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

static button_t button;
void button_task_init(button_task_callback_t on_press)
{
    button = (button_t){ .state = RELEASED, .on_press = on_press };
}
bool button_task_is_pressed(void) { return button.state == PRESSED || button.state == RELEASE_PENDING; }
uint32_t button_task_get_press_count(void) { return button.presses; }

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
    handle_button(&button, platform_button_read());
}
