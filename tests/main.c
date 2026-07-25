#include "core/logger.h"
#include "test.h"

int test_failures = 0;
int total_assertions = 0;

extern test_case logger_tests[];
extern int logger_tests_count;

static int total_test_cases = 0;
static void run_tests(const char *suite, test_case *test, int count) {
    for (int i = 0; i < count; i++) {
        RBINFO("[TEST] %s: %s", suite, test[i].name);
        test[i].fn();
    }
    total_test_cases += count;
}

int main(void) {
    run_tests("logger", logger_tests, logger_tests_count);

    if (test_failures > 0) {
        // TODO: should be handled differently (not fatal)
        RBFATAL("%d/%d assertion(s) failed.", test_failures, total_assertions);
        return 1;
    }
    RBINFO("All test cases (%d) passed", total_test_cases);
    return 0;
}
