#pragma once
#include <stdbool.h>
#include <stdint.h>
#ifndef PROFILING_ENABLED
#define PROFILING_ENABLED 1
#endif
#ifndef PROFILING_STOPWATCH_COUNT
#define PROFILING_STOPWATCH_COUNT 6
#endif
typedef struct {
    const char *name;
    uint64_t count, total_us, max_us;
} profiling_result_t;
#if PROFILING_ENABLED
void profiling_stopwatch_init(unsigned number, const char *name);
void profiling_start(unsigned number);
void profiling_stop(unsigned number);
bool profiling_get(unsigned number, profiling_result_t *result);
void profiling_reset(void);
#else
#define profiling_stopwatch_init(...) ((void)0)
#define profiling_start(...) ((void)0)
#define profiling_stop(...) ((void)0)
static inline bool profiling_get(unsigned n, profiling_result_t *r) { (void)n; (void)r; return false; }
#define profiling_reset() ((void)0)
#endif
