#pragma once

#include "core/logger.h"

typedef void (*test_fn)(void);

typedef struct test_case {
    const char *name;
    test_fn fn;
} test_case;

#define TEST(name) static void name(void)

#define EXPECT_TRUE(expr)                                                      \
    do {                                                                       \
        total_assertions++;                                                    \
        if (!(expr)) {                                                         \
            test_failures++;                                                   \
            RBERROR("[FAIL] %s:%d: %s", __FILE__, __LINE__, #expr);            \
        }                                                                      \
    } while (0)

extern int test_failures;
extern int total_assertions;
