#pragma once
#include <stdlib.h>

typedef enum
{
    LOG_LEVEL_TRACE = 0,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL,
    LOG_LEVEL_N
} LogLevel;

void log_out(LogLevel level, const char* fmt, ...);

#define LOG_TRACE(...) log_out(LOG_LEVEL_TRACE, __VA_ARGS__)
#define LOG_DEBUG(...) log_out(LOG_LEVEL_DEBUG, __VA_ARGS__)
#define LOG_INFO(...) log_out(LOG_LEVEL_INFO, __VA_ARGS__)
#define LOG_WARN(...) log_out(LOG_LEVEL_WARNING, __VA_ARGS__)
#define LOG_ERROR(...) log_out(LOG_LEVEL_ERROR, __VA_ARGS__)
#define LOG_FATAL(...) do { log_out(LOG_LEVEL_FATAL, __VA_ARGS__); exit(-1); } while (0)