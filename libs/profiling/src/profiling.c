#include "profiling/profiling.h"
#if PROFILING_ENABLED
#include "systime/systime.h"
typedef struct { profiling_result_t result; uint64_t start; bool active; } stopwatch_t;
static stopwatch_t watches[PROFILING_STOPWATCH_COUNT];
void profiling_stopwatch_init(unsigned n, const char *name)
{
    if (n < PROFILING_STOPWATCH_COUNT) watches[n] = (stopwatch_t){ .result.name = name };
}
void profiling_start(unsigned n)
{
    if (n < PROFILING_STOPWATCH_COUNT) { watches[n].start = systime_us(); watches[n].active = true; }
}
void profiling_stop(unsigned n)
{
    if (n >= PROFILING_STOPWATCH_COUNT || !watches[n].active) return;
    stopwatch_t *w = &watches[n];
    uint64_t duration = systime_us() - w->start;
    w->active = false;
    ++w->result.count;
    w->result.total_us += duration;
    if (duration > w->result.max_us) w->result.max_us = duration;
}
bool profiling_get(unsigned n, profiling_result_t *result)
{
    if (n >= PROFILING_STOPWATCH_COUNT || !watches[n].result.name) return false;
    *result = watches[n].result;
    return true;
}
void profiling_reset(void)
{
    for (unsigned i = 0; i < PROFILING_STOPWATCH_COUNT; ++i) {
        watches[i].result.count = watches[i].result.total_us = watches[i].result.max_us = 0;
        watches[i].active = false;
    }
}
#endif
