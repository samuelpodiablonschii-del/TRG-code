#include "trg_runtime.h"

#include <stdio.h>

char trg_platform_path_separator(void) {
#ifdef _WIN32
    return '\\';
#else
    return '/';
#endif
}

bool trg_platform_read_file(const char *path, trg_string *output,
                            const trg_allocator *allocator,
                            trg_diagnostic *diagnostic) {
    if (path == NULL || output == NULL) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_INVALID_ARGUMENT, path, 0, 0,
                           "path and output are required");
        return false;
    }

    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_IO, path, 0, 0,
                           "could not open file for reading");
        return false;
    }

    if (!trg_string_init(output, allocator)) {
        fclose(file);
        trg_diagnostic_set(diagnostic, TRG_ERROR_OUT_OF_MEMORY, path, 0, 0,
                           "could not initialize file buffer");
        return false;
    }

    unsigned char buffer[8192];
    bool success = true;
    for (;;) {
        size_t count = fread(buffer, 1, sizeof(buffer), file);
        if (count != 0 &&
            !trg_string_append_n(output, (const char *)buffer, count)) {
            success = false;
            break;
        }
        if (count < sizeof(buffer)) {
            if (ferror(file)) success = false;
            break;
        }
    }

    if (fclose(file) != 0) success = false;
    if (!success) {
        trg_string_destroy(output);
        trg_diagnostic_set(diagnostic, TRG_ERROR_IO, path, 0, 0,
                           "failed while reading file");
        return false;
    }

    trg_diagnostic_clear(diagnostic);
    return true;
}

bool trg_platform_write_file(const char *path, const void *bytes, size_t length,
                             trg_diagnostic *diagnostic) {
    if (path == NULL || (bytes == NULL && length != 0)) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_INVALID_ARGUMENT, path, 0, 0,
                           "path and byte buffer are required");
        return false;
    }

    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_IO, path, 0, 0,
                           "could not open file for writing");
        return false;
    }

    bool success = length == 0 || fwrite(bytes, 1, length, file) == length;
    if (fclose(file) != 0) success = false;
    if (!success) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_IO, path, 0, 0,
                           "failed while writing file");
        return false;
    }

    trg_diagnostic_clear(diagnostic);
    return true;
}
