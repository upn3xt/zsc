#ifndef ERROR_H
#define ERROR_H

// THIS INTERFACE AKA ENUM IS FOR OPERATIONS THAT MIGHT FAIL
typedef enum {
  OK = 0,
  ERR_IO,
  ERR_OOM,
} Error;

void error_check(Error err);

#endif
