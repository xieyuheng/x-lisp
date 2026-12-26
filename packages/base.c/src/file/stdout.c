#include "index.h"

// Process-global stdout redirection stack.
//
// Lazily initialized on first use and intentionally kept until process exit;
// there is no reset API. `stdout_push` and `stdout_drop` must be called in
// balanced LIFO order. The region and array backing the stack are reclaimed
// by the OS at process exit. Not thread-safe.
static region_t *stdout_region = NULL;
static array_t *stdout_stack = NULL;

void stdout_push(const char *filename) {
  if (!stdout_stack) {
    stdout_region = make_region();
    stdout_stack = make_array(stdout_region);
  }

  fflush(stdout);
  array_push(stdout_stack, (void *) (uintptr_t) os_dup(1));
  int fd = os_open_output_truncate(filename);
  assert(fd != -1);
  int ok = os_dup2(fd, 1);
  assert(ok != -1);
  os_close(fd);
  setbuf(stdout, NULL);
}

void stdout_drop(void) {
  assert(stdout_stack);
  assert(!array_is_empty(stdout_stack));

  fflush(stdout);
  int fd = (int) (uintptr_t) array_pop(stdout_stack);
  int ok = os_dup2(fd, 1);
  assert(ok != -1);
  os_close(fd);
}
