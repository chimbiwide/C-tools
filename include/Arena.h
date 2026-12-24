#ifndef ARENA_H
#define ARENA_H
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define ARENA_MAX_ALIGNMENT _Alignof(max_align_t)

typedef struct {
    unsigned char *buffer;
    size_t buffer_size;
    size_t curr_offset;
    size_t prev_offset;
} Arena;

void init_arena(Arena *arena, void* buffer, size_t buffer_size);
void *alloc_align_arena(Arena *arena, size_t size, size_t align);
void *alloc_arena(Arena *arena, size_t size);
// need to add resize arena
void free_arena(Arena *arena);

#endif
