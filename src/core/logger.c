#include "logger.h"

#include <stdarg.h>
#include <stdio.h>

#define MESSAGE_SIZE 32000

static const char *log_level_to_string(log_level level) {
    static const char *levels_string[] = {"[FATAL]", "[ERROR]", "[WARN]",
                                          "[INFO]",  "[DEBUG]", "[TRACE]"};

    if (level < LOG_LEVEL_FATAL || level > LOG_LEVEL_TRACE) {
        return "[UNKNOWN]";
    }

    return levels_string[level];
}

b8 init_logging(void) {
    // TODO
    return 1;
}

void shutdown_logging(void) {
    // TODO
}

void build_log(char *dest, size_t dest_size, log_level level,
               const char *message, va_list args) {
    if (!dest || dest_size == 0) {
        return;
    }

    const char *format = message ? message : "";
    int written = snprintf(dest, dest_size, "%s: ", log_level_to_string(level));

    if (written < 0) {
        dest[0] = '\0';
        return;
    }

    size_t offset = (size_t)written;
    if (offset >= dest_size) {
        return;
    }

    va_list args_copy;
    va_copy(args_copy, args);
    written = vsnprintf(dest + offset, dest_size - offset, format, args_copy);
    va_end(args_copy);

    if (written < 0) {
        dest[offset] = '\0';
        return;
    }

    offset += (size_t)written;
    if (offset >= dest_size) {
        return;
    }

    if (offset + 1 < dest_size) {
        dest[offset] = '\n';
        dest[offset + 1] = '\0';
    }
}

void log_output(log_level level, const char *message, ...) {
    char out_message[MESSAGE_SIZE];

    va_list args;
    va_start(args, message);
    build_log(out_message, MESSAGE_SIZE, level, message, args);
    va_end(args);

    // TODO: Platform specific
    fputs(out_message, stdout);
}
