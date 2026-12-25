#include "index.h"

static array_t *stack = NULL;

void stdout_push(const char *filename) {
  if (!stack) {
    stack = make_array();
  }

  fflush(stdout);
  array_push(stack, (void *) (int64_t) os_dup(1));
  int fd = os_open_output_truncate(filename);
  assert(fd != -1);
  int ok = os_dup2(fd, 1);
  assert(ok != -1);
  os_close(fd);
  setbuf(stdout, NULL);
}

void stdout_drop(void) {
  fflush(stdout);
  int fd = (int) (int64_t) array_pop(stack);
  int ok = os_dup2(fd, 1);
  assert(ok != -1);
  os_close(fd);
}
