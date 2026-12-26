#include "index.h"

fs_recursive_iter_t *fs_make_recursive_iter(const char *pathname) {
  assert(pathname);

  region_t *local_region = make_region();
  fs_recursive_iter_t *self = region_alloc(
    local_region,
    sizeof(fs_recursive_iter_t)
  );
  self->local_region = local_region;
  self->stack = make_array(local_region);
  self->path = make_path(local_region, pathname);
  char *stored_pathname = string_copy(local_region, pathname);
  array_push(self->stack, fs_make_iter(stored_pathname));
  return self;
}

void fs_recursive_iter_free(fs_recursive_iter_t *self) {
  assert(self);

  while (!array_is_empty(self->stack)) {
    fs_iter_t *iter = array_pop(self->stack);
    fs_iter_free(iter);
  }

  region_t *local_region = self->local_region;
  region_free(local_region);
}

char *fs_recursive_iter_next(region_t *region, fs_recursive_iter_t *self) {
  assert(region);
  assert(self);

  region_t *local_region = self->local_region;
  while (!array_is_empty(self->stack)) {
    fs_iter_t *iter = array_top(self->stack);
    char *name = fs_iter_next(region, iter);
    if (!name) {
      array_pop(self->stack);
      fs_iter_free(iter);
      continue;
    }

    path_t *full_path = make_path(local_region, iter->pathname);
    path_join(full_path, name);

    if (fs_is_directory(path_raw_string(full_path))) {
      array_push(
        self->stack,
        fs_make_iter(path_raw_string(full_path))
      );
    }

    path_t *relative_path = path_relative(
      local_region,
      self->path,
      full_path
    );
    return path_into_string(region, relative_path);
  }

  return NULL;
}
