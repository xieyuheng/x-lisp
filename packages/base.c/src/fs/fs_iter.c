#include "index.h"

fs_iter_t *fs_make_iter(const char *pathname) {
  assert(pathname);

  os_dir_t *dir = os_dir_open(pathname);
  assert(dir != NULL);

  size_t length = strlen(pathname);
  char *stored_pathname = malloc(length + 1);
  assert(stored_pathname);
  memcpy(stored_pathname, pathname, length + 1);

  fs_iter_t *self = malloc(sizeof(fs_iter_t));
  assert(self);
  self->dir = dir;
  self->pathname = stored_pathname;
  return self;
}

void fs_iter_free(fs_iter_t *self) {
  assert(self);

  if (self->dir) {
    os_dir_close(self->dir);
    self->dir = NULL;
  }
  free(self->pathname);
  self->pathname = NULL;
  free(self);
}

char *fs_iter_next(region_t *region, fs_iter_t *self) {
  assert(region);
  assert(self);

  if (!self->dir) return NULL;

  for (;;) {
    char *name = os_dir_next(region, self->dir);
    if (!name) {
      os_dir_close(self->dir);
      self->dir = NULL;
      return NULL;
    }

    if (string_equal(name, ".") || string_equal(name, "..")) {
      continue;
    }

    return name;
  }
}
