#include "index.h"

// Process-global stdout redirection stack.
//
// Lazily initialized on first use and intentionally kept until process exit;
// there is no reset API. `stdout_push` and `stdout_drop` must be called in
// balanced LIFO order. `stdout_push` also calls `setbuf(stdout, NULL)`, which
// permanently makes the process stdout unbuffered. Not thread-safe.
static array_t *stack = NULL;

void stdout_push(const char *filename) {
  if (!stack) {
    stack = make_array();
  }

  fflush(stdout);
  int saved_fd = os_dup(1);
  assert(saved_fd != -1);
  array_push(stack, (void *) (int64_t) saved_fd);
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
