#pragma once
#include <stdio.h>
#ifndef LOG_LEVEL
#define LOG_LEVEL 2
#endif
void log_prefix(const char *level, const char *function, int line);
#define LOG_ERR(...) do { if (LOG_LEVEL >= 1) { log_prefix("err", __func__, __LINE__); printf(__VA_ARGS__); } } while (0)
#define LOG_INF(...) do { if (LOG_LEVEL >= 2) { log_prefix("inf", __func__, __LINE__); printf(__VA_ARGS__); } } while (0)
#define LOG_DBG(...) do { if (LOG_LEVEL >= 3) { log_prefix("dbg", __func__, __LINE__); printf(__VA_ARGS__); } } while (0)
