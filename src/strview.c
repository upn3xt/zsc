#include "strview.h"
#include <string.h>

// TODO: WORK ON STRING VIEW

stringv string_new(char *value) {
  return (stringv){.data = value, .len = strlen(value)};
}
