#include "arena.h"
#include "arraylist.h"
// #include "error.h"
#include <stdio.h>

int main(void) {

  Arena *arena = arena_init(1024);
  ArrayList list = arraylist_init(arena, 10);
  int x = 10;
  arraylist_append(&list, &x, sizeof(x));
  // int *result = (int *)arraylist_getAtIndex(&list, 0);
  // printf("Result: %d\n", *result);

  arena_destroy(arena);
}
