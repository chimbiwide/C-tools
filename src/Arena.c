#include "../include/Arena.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

void init_arena(Arena *arena, void *buffer, size_t buffer_size) {
    arena->buffer = buffer;
    arena->buffer_size = buffer_size;
    arena->curr_offset = 0;
    arena->prev_offset = 0;
}

int is_power_of_two(uintptr_t x) {
    return x != 0 && (x & (x - 1)) == 0;
}

uintptr_t align_forward(uintptr_t ptr, size_t align) {
    uintptr_t pointer, alignment, modulo;

    assert(is_power_of_two(align));

    pointer = ptr;
    alignment = (uintptr_t)align;
    modulo = pointer & (alignment - 1);

    if (modulo != 0) {
        pointer += alignment - modulo;
    }
    return pointer;
}

void *alloc_align_arena(Arena *arena, size_t size, size_t align) {
    uintptr_t curr_ptr = (uintptr_t)arena->buffer + (uintptr_t)arena->curr_offset;
    uintptr_t offset = align_forward(curr_ptr, align);
    offset -= (uintptr_t)arena->buffer;

    if (offset <= arena->buffer_size && size <= arena->buffer_size - offset) {
        void *ptr = &arena->buffer[offset];
        arena->prev_offset = offset;
        arena->curr_offset = offset + size;

        memset(ptr, 0, size);
        return ptr;
    }
    return NULL;
}

void *alloc_arena(Arena *arena, size_t size) {
    return alloc_align_arena(arena, size, ARENA_MAX_ALIGNMENT);
}

void free_arena(Arena *arena) {
    arena->curr_offset = 0;
    arena->prev_offset = 0;
}
