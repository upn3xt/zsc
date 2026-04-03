#include "arena.h"
#include <stddef.h>
#include <string.h>
#include <sys/mman.h>

Arena *arena_init(size_t size) {
  size_t total_size = sizeof(Arena) + size;
  void *region = mmap(NULL, total_size, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (region == MAP_FAILED) {
    return NULL;
  }

  Arena *arena = (Arena *)region;

  arena->memory = (char *)region + sizeof(Arena);
  arena->size = size;
  arena->offset = 0;
  return arena;
}

void *arena_alloc(Arena *arena, size_t size, size_t alignment) {
  if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
    return NULL;
  }

  size_t aligned_offset = (arena->offset + alignment - 1) & ~(alignment - 1);

  if (aligned_offset + size > arena->size) {
    return NULL;
  }

  void *next_free_addr = arena->memory + aligned_offset;
  memset(next_free_addr, 0, size);

  return next_free_addr;
}

void arena_free(Arena *arena) { arena->offset = 0; }

int arena_destroy(Arena *arena) {
  return munmap(arena->memory, sizeof(Arena) + arena->size);
}
