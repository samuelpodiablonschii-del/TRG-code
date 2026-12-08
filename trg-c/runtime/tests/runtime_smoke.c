#include "trg_runtime.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *plain_alloc(void *context, size_t size) {
    (void)context;
    return malloc(size);
}
static void plain_free(void *context, void *memory) {
    (void)context;
    free(memory);
}
typedef struct failing_allocator_state {
    size_t calls;
    size_t fail_on_call;
} failing_allocator_state;
static void *controlled_alloc(void *context, size_t size) {
    failing_allocator_state *state = (failing_allocator_state *)context;
    state->calls++;
    if (state->fail_on_call != 0 && state->calls == state->fail_on_call)
        return NULL;
    return malloc(size);
}
static void controlled_free(void *context, void *memory) {
    (void)context;
    free(memory);
}

int main(void) {
    size_t n = 0;
    assert(trg_size_add(12, 30, &n) && n == 42);
    assert(!trg_size_add(SIZE_MAX, 1, &n));
    assert(trg_size_multiply(7, 6, &n) && n == 42);
    assert(!trg_size_multiply(SIZE_MAX, 2, &n));

    trg_arena arena;
    assert(trg_arena_init(&arena, 1024, NULL));
    void *a = trg_arena_alloc(&arena, 17, 16);
    void *b = trg_arena_alloc(&arena, 64, 64);
    assert(a != NULL && b != NULL);
    assert(((uintptr_t)a % 16) == 0 && ((uintptr_t)b % 64) == 0);
    assert(arena.bytes_used >= 81);
    assert(trg_arena_alloc(&arena, 8, 3) == NULL);
    trg_arena_reset(&arena);
    assert(arena.bytes_used == 0);
    trg_arena_destroy(&arena);

    trg_string string;
    assert(trg_string_from_cstr(&string, "TRG", NULL));
    assert(trg_string_append(&string, " runtime"));
    assert(trg_string_append_n(&string, "!", 1));
    assert(trg_string_equals_cstr(&string, "TRG runtime!"));

    /* Appending from the string's own storage must survive a buffer move. */
    trg_string self;
    assert(trg_string_from_cstr(&self, "0123456789abcdef", NULL));
    assert(trg_string_append(&self, self.data));
    assert(trg_string_equals_cstr(&self, "0123456789abcdef0123456789abcdef"));
    assert(trg_string_append_n(&self, self.data + 4, 4));
    assert(trg_string_equals_cstr(&self, "0123456789abcdef0123456789abcdef4567"));
    assert(!trg_string_append_n(&self, self.data + 2, self.length));
    trg_string_destroy(&self);

    trg_string clone;
    assert(trg_string_clone(&clone, &string));
    trg_string_clear(&string);
    assert(trg_string_equals_cstr(&clone, "TRG runtime!"));

    trg_allocator no_realloc = { plain_alloc, NULL, plain_free, NULL };
    trg_string custom;
    assert(trg_string_init(&custom, &no_realloc));
    assert(trg_string_append(&custom, "custom allocator remains supported without realloc callbacks"));
    assert(trg_string_append(&custom, "; growth uses allocate-copy-free"));
    assert(custom.length > 16);
    trg_string_destroy(&custom);

    /* Allocation failure must leave the existing string valid and unchanged. */
    {
        failing_allocator_state state = { 0, 2 };
        trg_allocator failing = { controlled_alloc, NULL, controlled_free, &state };
        trg_string guarded;
        assert(trg_string_init(&guarded, &failing));
        assert(trg_string_append(&guarded, "kept"));
        assert(!trg_string_append(&guarded,
                                  " this append must fail while growing the allocation"));
        assert(trg_string_equals_cstr(&guarded, "kept"));
        trg_string_destroy(&guarded);
    }

    /* Arena allocation failure must return NULL without corrupting the arena. */
    {
        failing_allocator_state state = { 0, 1 };
        trg_allocator failing = { controlled_alloc, NULL, controlled_free, &state };
        trg_arena failing_arena;
        assert(trg_arena_init(&failing_arena, 1024, &failing));
        assert(trg_arena_alloc(&failing_arena, 32, 8) == NULL);
        assert(failing_arena.first == NULL);
        assert(failing_arena.bytes_reserved == 0);
        trg_arena_destroy(&failing_arena);
    }

    trg_value value;
    assert(trg_value_make_string(&value, "owned word", NULL));
    trg_value duplicate;
    assert(trg_value_copy(&duplicate, &value));
    trg_value_destroy(&value);
    assert(duplicate.type == TRG_VALUE_STRING);
    assert(trg_string_equals_cstr(&duplicate.as.string, "owned word"));
    assert(strcmp(trg_value_type_name(duplicate.type), "word") == 0);
    trg_value_destroy(&duplicate);
    trg_string_destroy(&clone);
    trg_string_destroy(&string);

    trg_diagnostic diagnostic;
    trg_diagnostic_set(&diagnostic, TRG_ERROR_SYNTAX, "example.trg", 8, 3,
                       "unexpected token");
    assert(diagnostic.code == TRG_ERROR_SYNTAX);
    assert(diagnostic.line == 8 && diagnostic.column == 3);
    assert(strcmp(diagnostic.source, "example.trg") == 0);
    assert(strcmp(trg_error_code_name(diagnostic.code), "syntax") == 0);
    trg_diagnostic_clear(&diagnostic);
    assert(diagnostic.code == TRG_ERROR_NONE);

    /* Exercise binary file helpers, including embedded zero bytes. */
    {
        static const char path[] = "trg-runtime-smoke.tmp";
        static const unsigned char expected[] = { 'T', 'R', 'G', 0, 'C', 0xff };
        trg_string file_data;
        assert(trg_platform_write_file(path, expected, sizeof(expected), &diagnostic));
        assert(trg_platform_read_file(path, &file_data, NULL, &diagnostic));
        assert(file_data.length == sizeof(expected));
        assert(memcmp(file_data.data, expected, sizeof(expected)) == 0);
        trg_string_destroy(&file_data);
        assert(remove(path) == 0);
        assert(!trg_platform_read_file("trg-runtime-file-that-does-not-exist.tmp",
                                       &file_data, NULL, &diagnostic));
        assert(diagnostic.code == TRG_ERROR_IO);
    }

    assert(trg_platform_path_separator() == '/' ||
           trg_platform_path_separator() == '\\');
    puts("TRG C runtime foundation tests passed.");
    return 0;
}
