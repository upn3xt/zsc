#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include "arena.h"
#include <stddef.h>

typedef struct {
  Arena *arena;
  size_t capacity;
  size_t index;
  void **items;
} ArrayList;

ArrayList arraylist_init(Arena *arena, size_t size);
void arraylist_append(ArrayList *list, void *item, size_t size);
void *arraylist_getAtIndex(ArrayList *list, int index);
void arraylist_removeAtIndex(ArrayList *list, int index);

#endif
