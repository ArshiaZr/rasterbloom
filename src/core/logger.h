#pragma once

#include "defines.h"
#include <stdarg.h>
#include <stddef.h>

#ifndef LOG_WARN_ENABLED
#define LOG_WARN_ENABLED 1
#endif

#ifndef LOG_INFO_ENABLED
#define LOG_INFO_ENABLED 1
#endif

#ifndef LOG_DEBUG_ENABLED
#if RBRELEASE == 1
#define LOG_DEBUG_ENABLED 0
#else
#define LOG_DEBUG_ENABLED 1
#endif
#endif

#ifndef LOG_TRACE_ENABLED
#if RBRELEASE == 1
#define LOG_TRACE_ENABLED 0
#else
#define LOG_TRACE_ENABLED 1
#endif
#endif

typedef enum log_level {
    LOG_LEVEL_FATAL = 0,
    LOG_LEVEL_ERROR = 1,
    LOG_LEVEL_WARN = 2,
    LOG_LEVEL_INFO = 3,
    LOG_LEVEL_DEBUG = 4,
    LOG_LEVEL_TRACE = 5,
} log_level;

b8 init_logging(void);
void shutdown_logging(void);

void build_log(char *dest, size_t dest_size, log_level level,
               const char *message, va_list args);
RBAPI void log_output(log_level level, const char *message, ...);

#ifndef RBFATAL
#define RBFATAL(...) log_output(LOG_LEVEL_FATAL, __VA_ARGS__)
#endif

#ifndef RBERROR
#define RBERROR(...) log_output(LOG_LEVEL_ERROR, __VA_ARGS__)
#endif

#if LOG_WARN_ENABLED == 1
#ifndef RBWARN
#define RBWARN(...) log_output(LOG_LEVEL_WARN, __VA_ARGS__)
#endif
#else
#define RBWARN(...) ((void)0)
#endif

#if LOG_INFO_ENABLED == 1
#ifndef RBINFO
#define RBINFO(...) log_output(LOG_LEVEL_INFO, __VA_ARGS__)
#endif
#else
#define RBINFO(...) ((void)0)
#endif

#if LOG_DEBUG_ENABLED == 1
#ifndef RBDEBUG
#define RBDEBUG(...) log_output(LOG_LEVEL_DEBUG, __VA_ARGS__)
#endif
#else
#define RBDEBUG(...) ((void)0)
#endif

#if LOG_TRACE_ENABLED == 1
#ifndef RBTRACE
#define RBTRACE(...) log_output(LOG_LEVEL_TRACE, __VA_ARGS__)
#endif
#else
#define RBTRACE(...) ((void)0)
#endif
