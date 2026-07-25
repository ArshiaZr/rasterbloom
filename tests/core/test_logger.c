#include "core/asserts.h"
#include "core/logger.h"
#include "test.h"
#include <stdarg.h>
#include <string.h>

static void build_log_test(char *dest, size_t dest_size, log_level level,
                           const char *message, ...) {
    va_list args;
    va_start(args, message);
    build_log(dest, dest_size, level, message, args);
    va_end(args);
}

TEST(test_log_level_values) {
    EXPECT_TRUE(LOG_LEVEL_FATAL == 0);
    EXPECT_TRUE(LOG_LEVEL_ERROR == 1);
    EXPECT_TRUE(LOG_LEVEL_WARN == 2);
    EXPECT_TRUE(LOG_LEVEL_INFO == 3);
    EXPECT_TRUE(LOG_LEVEL_DEBUG == 4);
    EXPECT_TRUE(LOG_LEVEL_TRACE == 5);
}

TEST(test_log_without_message) {
    char to_test[64] = {0};
    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_FATAL, "");
    EXPECT_TRUE(strcmp(to_test, "[FATAL]: \n") == 0);

    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_ERROR, "");
    EXPECT_TRUE(strcmp(to_test, "[ERROR]: \n") == 0);

    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_WARN, "");
    EXPECT_TRUE(strcmp(to_test, "[WARN]: \n") == 0);

    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_INFO, "");
    EXPECT_TRUE(strcmp(to_test, "[INFO]: \n") == 0);

    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_DEBUG, "");
    EXPECT_TRUE(strcmp(to_test, "[DEBUG]: \n") == 0);

    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_TRACE, "");
    EXPECT_TRUE(strcmp(to_test, "[TRACE]: \n") == 0);
}

TEST(test_log_with_formatted_message) {
    char to_test[64] = {0};
    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_INFO, "value=%d", 42);
    EXPECT_TRUE(strcmp(to_test, "[INFO]: value=42\n") == 0);
}

TEST(test_log_with_null_message) {
    char to_test[64] = {0};
    build_log_test(to_test, sizeof(to_test), LOG_LEVEL_WARN, NULL);
    EXPECT_TRUE(strcmp(to_test, "[WARN]: \n") == 0);
}

TEST(test_log_with_invalid_level) {
    char to_test[64] = {0};
    build_log_test(to_test, sizeof(to_test), (log_level)999, "");
    EXPECT_TRUE(strcmp(to_test, "[UNKNOWN]: \n") == 0);
}

test_case logger_tests[] = {
    {"log level values", test_log_level_values},
    {"log without message", test_log_without_message},
    {"log with formatted message", test_log_with_formatted_message},
    {"log with null message", test_log_with_null_message},
    {"log with invalid level", test_log_with_invalid_level},
};

int logger_tests_count = sizeof(logger_tests) / sizeof(logger_tests[0]);
