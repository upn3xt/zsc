#include "arraylist.h"
#include "arena.h"
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ArrayList arraylist_init(Arena *arena, size_t size) {
  ArrayList a = {.arena = arena, .items = {}, .capacity = size, .index = 0};
  a.items = arena_alloc(arena, size, size);
  return a;
}

void arraylist_append(ArrayList *list, void *item, size_t item_size) {

  if (list->index >= list->capacity) {
    printf("OUT OF MEMORY ERROR. Exiting...");
    exit(1);
  }
  // memcpy(list->items, item, item_size);
  list->items[list->index] = item;
  list->index += 1;
}

void *arraylist_getAtIndex(ArrayList *list, int index) {
  return list->items[index];
}
