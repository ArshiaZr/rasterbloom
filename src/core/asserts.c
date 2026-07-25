#include "asserts.h"
#include "logger.h"

void report_assertion_failure(const char *expression, const char *message,
                              const char *file, int line) {
    RBFATAL("Assertion Failure: %s, message: %s, in file: %s, line: %d",
            expression, message, file, line);
}
