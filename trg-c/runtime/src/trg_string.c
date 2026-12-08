#include "trg_runtime.h"
#include <stdint.h>
#include <string.h>

static bool copy_allocator(trg_allocator *destination, const trg_allocator *source) {
    if (source == NULL) source = trg_default_allocator();
    if (source->allocate == NULL || source->deallocate == NULL) return false;
    *destination = *source;
    return true;
}

bool trg_string_init(trg_string *string, const trg_allocator *allocator) {
    if (string == NULL) return false;
    memset(string, 0, sizeof(*string));
    return copy_allocator(&string->allocator, allocator);
}

bool trg_string_reserve(trg_string *string, size_t capacity) {
    if (string == NULL) return false;
    if (capacity <= string->capacity) return true;

    size_t grown = string->capacity < 16 ? 16 : string->capacity;
    size_t allocation_size;
    while (grown < capacity) {
        if (grown > SIZE_MAX / 2) {
            grown = capacity;
            break;
        }
        grown *= 2;
    }
    if (!trg_size_add(grown, 1, &allocation_size)) return false;

    char *replacement;
    if (string->data != NULL && string->allocator.reallocate != NULL) {
        replacement = (char *)string->allocator.reallocate(
            string->allocator.context, string->data, allocation_size);
    } else {
        replacement = (char *)string->allocator.allocate(
            string->allocator.context, allocation_size);
        if (replacement != NULL && string->data != NULL) {
            memcpy(replacement, string->data, string->length + 1);
            string->allocator.deallocate(string->allocator.context, string->data);
        } else if (replacement != NULL) {
            replacement[0] = '\0';
        }
    }

    if (replacement == NULL) return false;
    string->data = replacement;
    string->capacity = grown;
    if (string->length == 0) string->data[0] = '\0';
    return true;
}

bool trg_string_append_n(trg_string *string, const char *text, size_t length) {
    if (string == NULL || (text == NULL && length != 0)) return false;

    /* Preserve self-appends across a realloc or allocate-copy-free growth. */
    bool aliases_string = false;
    size_t source_offset = 0;
    if (text != NULL && string->data != NULL) {
        uintptr_t source_address = (uintptr_t)(const void *)text;
        uintptr_t data_address = (uintptr_t)(void *)string->data;
        if (source_address >= data_address &&
            source_address - data_address <= string->length) {
            source_offset = (size_t)(source_address - data_address);
            if (length > string->length - source_offset) return false;
            aliases_string = true;
        }
    }

    size_t new_length;
    if (!trg_size_add(string->length, length, &new_length)) return false;
    if (!trg_string_reserve(string, new_length)) return false;
    if (aliases_string) text = string->data + source_offset;
    if (length != 0) memmove(string->data + string->length, text, length);
    string->length = new_length;
    string->data[string->length] = '\0';
    return true;
}

bool trg_string_append(trg_string *string, const char *text) {
    if (string == NULL || text == NULL) return false;
    size_t length;
    if (string->data != NULL) {
        uintptr_t source_address = (uintptr_t)(const void *)text;
        uintptr_t data_address = (uintptr_t)(void *)string->data;
        if (source_address >= data_address &&
            source_address - data_address <= string->length) {
            length = string->length - (size_t)(source_address - data_address);
            return trg_string_append_n(string, text, length);
        }
    }
    return trg_string_append_n(string, text, strlen(text));
}

bool trg_string_from_cstr(trg_string *string, const char *text,
                          const trg_allocator *allocator) {
    if (text == NULL || !trg_string_init(string, allocator)) return false;
    if (!trg_string_append_n(string, text, strlen(text))) {
        trg_string_destroy(string);
        return false;
    }
    return true;
}

bool trg_string_clone(trg_string *destination, const trg_string *source) {
    if (destination == NULL || source == NULL) return false;
    if (!trg_string_init(destination, &source->allocator)) return false;
    if (!trg_string_append_n(destination, source->data != NULL ? source->data : "",
                             source->length)) {
        trg_string_destroy(destination);
        return false;
    }
    return true;
}

void trg_string_clear(trg_string *string) {
    if (string == NULL) return;
    string->length = 0;
    if (string->data != NULL) string->data[0] = '\0';
}

void trg_string_destroy(trg_string *string) {
    if (string == NULL) return;
    trg_free(&string->allocator, string->data);
    memset(string, 0, sizeof(*string));
}

bool trg_string_equals_cstr(const trg_string *string, const char *text) {
    if (string == NULL || text == NULL) return false;
    size_t length = strlen(text);
    return string->length == length &&
           (length == 0 || (string->data != NULL &&
                            memcmp(string->data, text, length) == 0));
}
