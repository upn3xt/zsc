#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <string.h>
#include <sys/mman.h>

typedef struct {
  void *memory;
  size_t size;
  size_t offset;
} Arena;

// Initializes an arena that reserves memory with N bytes
Arena *arena_init(size_t size);
void *arena_alloc(Arena *arena, size_t size, size_t alignment);
void arena_free(Arena *arena);
int arena_destroy(Arena *arena);
#endif
