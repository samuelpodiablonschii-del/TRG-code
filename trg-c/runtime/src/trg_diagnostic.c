#include "trg_runtime.h"

#include <string.h>

static void copy_text(char *destination, size_t capacity, const char *source) {
    if (capacity == 0) return;
    if (source == NULL) source = "";
    size_t length = strlen(source);
    if (length >= capacity) length = capacity - 1;
    memcpy(destination, source, length);
    destination[length] = '\0';
}

void trg_diagnostic_clear(trg_diagnostic *diagnostic) {
    if (diagnostic != NULL) memset(diagnostic, 0, sizeof(*diagnostic));
}

void trg_diagnostic_set(trg_diagnostic *diagnostic, trg_error_code code,
                        const char *source, size_t line, size_t column,
                        const char *message) {
    if (diagnostic == NULL) return;
    diagnostic->code = code;
    diagnostic->line = line;
    diagnostic->column = column;
    copy_text(diagnostic->source, sizeof(diagnostic->source), source);
    copy_text(diagnostic->message, sizeof(diagnostic->message), message);
}

const char *trg_error_code_name(trg_error_code code) {
    switch (code) {
        case TRG_ERROR_NONE: return "none";
        case TRG_ERROR_OUT_OF_MEMORY: return "out_of_memory";
        case TRG_ERROR_IO: return "io";
        case TRG_ERROR_INVALID_ARGUMENT: return "invalid_argument";
        case TRG_ERROR_OVERFLOW: return "overflow";
        case TRG_ERROR_SYNTAX: return "syntax";
        case TRG_ERROR_TYPE: return "type";
        case TRG_ERROR_RUNTIME: return "runtime";
        case TRG_ERROR_UNSUPPORTED: return "unsupported";
        default: return "unknown";
    }
}
