#ifndef TRG_RUNTIME_H
#define TRG_RUNTIME_H

/*
 * Public TRG C runtime foundation API.
 *
 * The API is C11 and has C linkage when included from C++. Allocator
 * descriptors are copied by runtime objects; their callback context must
 * remain alive until every object using that allocator has been destroyed.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*trg_alloc_fn)(void *context, size_t size);
typedef void *(*trg_realloc_fn)(void *context, void *memory, size_t size);
typedef void (*trg_free_fn)(void *context, void *memory);

typedef struct trg_allocator {
    trg_alloc_fn allocate;
    trg_realloc_fn reallocate; /* Optional. NULL means allocate-copy-free. */
    trg_free_fn deallocate;
    void *context;
} trg_allocator;

const trg_allocator *trg_default_allocator(void);
void *trg_alloc(const trg_allocator *allocator, size_t size);
/* If reallocate is absent, a non-NULL memory pointer cannot be resized. */
void *trg_realloc(const trg_allocator *allocator, void *memory, size_t size);
void trg_free(const trg_allocator *allocator, void *memory);
bool trg_size_add(size_t left, size_t right, size_t *result);
bool trg_size_multiply(size_t left, size_t right, size_t *result);

typedef struct trg_arena_block trg_arena_block;
typedef struct trg_arena {
    trg_allocator allocator;
    trg_arena_block *first;
    size_t default_block_size;
    size_t bytes_reserved;
    size_t bytes_used;
} trg_arena;

/* Alignment must be zero (treated as one) or a power of two. */
bool trg_arena_init(trg_arena *arena, size_t block_size,
                    const trg_allocator *allocator);
void *trg_arena_alloc(trg_arena *arena, size_t size, size_t alignment);
/* Reset retains allocated blocks for reuse; destroy releases all blocks. */
void trg_arena_reset(trg_arena *arena);
void trg_arena_destroy(trg_arena *arena);

typedef struct trg_string {
    char *data;
    size_t length;   /* Byte count; embedded zero bytes are permitted. */
    size_t capacity; /* Excludes the trailing NUL byte. */
    trg_allocator allocator;
} trg_string;

bool trg_string_init(trg_string *string, const trg_allocator *allocator);
bool trg_string_from_cstr(trg_string *string, const char *text,
                          const trg_allocator *allocator);
bool trg_string_clone(trg_string *destination, const trg_string *source);
bool trg_string_reserve(trg_string *string, size_t capacity);
/* Appending a slice of the same string is supported, including on growth. */
bool trg_string_append_n(trg_string *string, const char *text, size_t length);
bool trg_string_append(trg_string *string, const char *text);
void trg_string_clear(trg_string *string);
void trg_string_destroy(trg_string *string);
bool trg_string_equals_cstr(const trg_string *string, const char *text);

typedef enum trg_value_type {
    TRG_VALUE_NIL = 0,
    TRG_VALUE_BOOLEAN,
    TRG_VALUE_NUMBER,
    TRG_VALUE_STRING,
    TRG_VALUE_COLOR
} trg_value_type;

typedef struct trg_value {
    trg_value_type type;
    union {
        bool boolean;
        double number;
        trg_string string;
        uint32_t color; /* RGBA packed as 0xRRGGBBAA. */
    } as;
} trg_value;

trg_value trg_value_nil(void);
trg_value trg_value_boolean(bool value);
trg_value trg_value_number(double value);
trg_value trg_value_color(uint32_t rgba);
bool trg_value_make_string(trg_value *value, const char *text,
                           const trg_allocator *allocator);
/* Destination must be uninitialized or already destroyed before copying. */
bool trg_value_copy(trg_value *destination, const trg_value *source);
void trg_value_destroy(trg_value *value);
const char *trg_value_type_name(trg_value_type type);

typedef enum trg_error_code {
    TRG_ERROR_NONE = 0,
    TRG_ERROR_OUT_OF_MEMORY,
    TRG_ERROR_IO,
    TRG_ERROR_INVALID_ARGUMENT,
    TRG_ERROR_OVERFLOW,
    TRG_ERROR_SYNTAX,
    TRG_ERROR_TYPE,
    TRG_ERROR_RUNTIME,
    TRG_ERROR_UNSUPPORTED
} trg_error_code;

typedef struct trg_diagnostic {
    trg_error_code code;
    size_t line;
    size_t column;
    char source[256];
    char message[512];
} trg_diagnostic;

void trg_diagnostic_clear(trg_diagnostic *diagnostic);
void trg_diagnostic_set(trg_diagnostic *diagnostic, trg_error_code code,
                        const char *source, size_t line, size_t column,
                        const char *message);
const char *trg_error_code_name(trg_error_code code);

/* File helpers operate on bytes; read_file initializes output on success. */
bool trg_platform_read_file(const char *path, trg_string *output,
                            const trg_allocator *allocator,
                            trg_diagnostic *diagnostic);
bool trg_platform_write_file(const char *path, const void *bytes, size_t length,
                             trg_diagnostic *diagnostic);
char trg_platform_path_separator(void);

#ifdef __cplusplus
}
#endif

#endif
