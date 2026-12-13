#include "pi-task/pi-task.h"
#include "systime/systime.h"
#define PI_TERMS_PER_CALL 32
static pi_state_t state;
static uint32_t index_term, total_terms;
static double sum;
static uint64_t started_us, elapsed_ms;
void pi_task_init(void) { state = PI_STATE_IDLE; sum = 0; elapsed_ms = 0; }
bool pi_task_start(uint32_t terms)
{
    if (!terms || state == PI_STATE_RUN) return false;
    index_term = 0; total_terms = terms; sum = 0;
    started_us = systime_us(); state = PI_STATE_RUN;
    return true;
}
void pi_task_handle(void)
{
    if (state != PI_STATE_RUN) return;
    for (unsigned n = 0; n < PI_TERMS_PER_CALL && index_term < total_terms; ++n) {
        sum += (index_term & 1u ? -1.0 : 1.0) / (2.0 * index_term + 1.0);
        ++index_term;
    }
    if (index_term == total_terms) {
        elapsed_ms = (systime_us() - started_us) / 1000;
        state = PI_STATE_DONE;
    }
}
pi_state_t pi_task_get_state(void) { return state; }
double pi_task_get_result(void) { return 4.0 * sum; }
uint64_t pi_task_get_elapsed_ms(void) { return elapsed_ms; }
