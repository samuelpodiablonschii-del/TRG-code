#include "trg_runtime.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void *default_allocate(void *context, size_t size) {
    (void)context;
    return malloc(size);
}
static void *default_reallocate(void *context, void *memory, size_t size) {
    (void)context;
    return realloc(memory, size);
}
static void default_deallocate(void *context, void *memory) {
    (void)context;
    free(memory);
}
static const trg_allocator default_a = {
    default_allocate, default_reallocate, default_deallocate, NULL
};

const trg_allocator *trg_default_allocator(void) {
    return &default_a;
}

static const trg_allocator *valid_allocator(const trg_allocator *allocator) {
    if (allocator == NULL) return &default_a;
    if (allocator->allocate == NULL || allocator->deallocate == NULL) return NULL;
    return allocator;
}

void *trg_alloc(const trg_allocator *allocator, size_t size) {
    allocator = valid_allocator(allocator);
    if (allocator == NULL || size == 0) return NULL;
    return allocator->allocate(allocator->context, size);
}

void *trg_realloc(const trg_allocator *allocator, void *memory, size_t size) {
    allocator = valid_allocator(allocator);
    if (allocator == NULL) return NULL;
    if (memory == NULL) return size == 0 ? NULL : allocator->allocate(allocator->context, size);
    if (size == 0) {
        allocator->deallocate(allocator->context, memory);
        return NULL;
    }
    /* A custom allocator without realloc cannot safely grow an unknown-size block. */
    if (allocator->reallocate == NULL) return NULL;
    return allocator->reallocate(allocator->context, memory, size);
}

void trg_free(const trg_allocator *allocator, void *memory) {
    allocator = valid_allocator(allocator);
    if (allocator != NULL && memory != NULL)
        allocator->deallocate(allocator->context, memory);
}

bool trg_size_add(size_t left, size_t right, size_t *result) {
    if (result == NULL || right > SIZE_MAX - left) return false;
    *result = left + right;
    return true;
}

bool trg_size_multiply(size_t left, size_t right, size_t *result) {
    if (result == NULL || (left != 0 && right > SIZE_MAX / left)) return false;
    *result = left * right;
    return true;
}

struct trg_arena_block {
    struct trg_arena_block *next;
    size_t capacity;
    size_t used;
    unsigned char data[];
};

bool trg_arena_init(trg_arena *arena, size_t block_size,
                    const trg_allocator *allocator) {
    if (arena == NULL) return false;
    memset(arena, 0, sizeof(*arena));
    allocator = valid_allocator(allocator);
    if (allocator == NULL) return false;
    arena->allocator = *allocator;
    arena->default_block_size = block_size < 1024 ? 4096 : block_size;
    return true;
}

void *trg_arena_alloc(trg_arena *arena, size_t size, size_t alignment) {
    if (arena == NULL || size == 0) return NULL;
    if (alignment == 0) alignment = 1;
    if ((alignment & (alignment - 1)) != 0) return NULL;

    for (trg_arena_block *block = arena->first;
         block != NULL; block = block->next) {
        uintptr_t current = (uintptr_t)(void *)block->data;
        if (block->used > UINTPTR_MAX - current) return NULL;
        current += block->used;
        if (current > UINTPTR_MAX - (alignment - 1)) return NULL;
        uintptr_t aligned = (current + (alignment - 1)) &
                            ~(uintptr_t)(alignment - 1);
        size_t padding = (size_t)(aligned - current);
        size_t needed;
        if (trg_size_add(block->used, padding, &needed) &&
            trg_size_add(needed, size, &needed) &&
            needed <= block->capacity) {
            size_t consumed;
            if (!trg_size_add(padding, size, &consumed) ||
                arena->bytes_used > SIZE_MAX - consumed) return NULL;
            block->used = needed;
            arena->bytes_used += consumed;
            return (void *)aligned;
        }
    }

    size_t capacity = arena->default_block_size;
    size_t minimum;
    size_t allocation_size;
    if (!trg_size_add(size, alignment - 1, &minimum)) return NULL;
    if (capacity < minimum) capacity = minimum;
    if (!trg_size_add(sizeof(trg_arena_block), capacity, &allocation_size))
        return NULL;
    if (arena->bytes_reserved > SIZE_MAX - capacity) return NULL;

    trg_arena_block *block =
        (trg_arena_block *)trg_alloc(&arena->allocator, allocation_size);
    if (block == NULL) return NULL;
    block->next = arena->first;
    block->capacity = capacity;
    block->used = 0;
    arena->first = block;
    arena->bytes_reserved += capacity;
    return trg_arena_alloc(arena, size, alignment);
}

void trg_arena_reset(trg_arena *arena) {
    if (arena == NULL) return;
    for (trg_arena_block *block = arena->first;
         block != NULL; block = block->next)
        block->used = 0;
    arena->bytes_used = 0;
}

void trg_arena_destroy(trg_arena *arena) {
    if (arena == NULL) return;
    trg_arena_block *block = arena->first;
    while (block != NULL) {
        trg_arena_block *next = block->next;
        trg_free(&arena->allocator, block);
        block = next;
    }
    memset(arena, 0, sizeof(*arena));
}
