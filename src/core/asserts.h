#pragma once

#include "defines.h"

#ifndef RBASSERTION_ENABLED
#define RBASSERTION_ENABLED 1
#endif

#ifndef ASSERTION_BREAK_ENABLED
#define ASSERTION_BREAK_ENABLED 1
#endif

#if RBASSERTION_ENABLED
#if defined(_MSC_VER)
#include <intrin.h>
#define debug_break() __debugbreak()
#else
#define debug_break() __builtin_trap()
#endif

RBAPI void report_assertion_failure(const char *expression, const char *message,
                                    const char *file, int line);

#if ASSERTION_BREAK_ENABLED == 1
#define ASSERTION_BREAK() debug_break()
#else
#define ASSERTION_BREAK()
#endif

#define RBASSERT(expr)                                                         \
    do {                                                                       \
        if (!(expr)) {                                                         \
            report_assertion_failure(#expr, "", __FILE__, __LINE__);           \
            ASSERTION_BREAK();                                                 \
        }                                                                      \
    } while (0)

#define RBASSERT_MSG(expr, message)                                            \
    do {                                                                       \
        if (!(expr)) {                                                         \
            report_assertion_failure(#expr, message, __FILE__, __LINE__);      \
            ASSERTION_BREAK();                                                 \
        }                                                                      \
    } while (0)

#else
#define RBASSERT(expr) ((void)0)
#define RBASSERT_MSG(expr, message) ((void)0)

#endif
