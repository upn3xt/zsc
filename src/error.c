#include "error.h"
#include <stdio.h>
#include <stdlib.h>

void error_check(Error err) {
  switch (err) {
  case OK:
    break;
  case ERR_IO:
    printf("error: %d\nIO operation failed.", ERR_IO);
    exit(0);
    break;
  case ERR_OOM:
    printf("error: %d\nOOM operation failed.", ERR_OOM);
    exit(0);
    break;
  }
}
