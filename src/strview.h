#ifndef STRVIEW_H
#define STRVIEW_H

#include "error.h"
#include <stddef.h>

typedef struct {
  size_t len;
  char *data;
} stringv;

typedef union {
} a;

stringv string_new(char *value);
#endif
