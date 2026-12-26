#include "index.h"

fs_recursive_iter_t *fs_make_recursive_iter(const char *pathname) {
  assert(pathname);

  region_t *self_region = make_region();
  fs_recursive_iter_t *self = region_alloc(
    self_region,
    sizeof(fs_recursive_iter_t)
  );
  self->self_region = self_region;
  self->temp_region = make_region();
  self->stack = make_array(self_region);
  self->path = make_path(self_region, pathname);
  array_push(self->stack, fs_make_iter(pathname));
  return self;
}

void fs_recursive_iter_free(fs_recursive_iter_t *self) {
  assert(self);

  while (!array_is_empty(self->stack)) {
    fs_iter_t *iter = array_pop(self->stack);
    fs_iter_free(iter);
  }

  region_t *temp_region = self->temp_region;
  region_t *self_region = self->self_region;
  region_free(temp_region);
  region_free(self_region);
}

// Advance the directory stack to the next available entry name.
static char *fs_recursive_iter_next_top_name(
  region_t *temp_region,
  fs_recursive_iter_t *self
) {
  while (!array_is_empty(self->stack)) {
    fs_iter_t *dir_iter = array_top(self->stack);
    char *name = fs_iter_next(temp_region, dir_iter);
    if (name) {
      return name;
    }

    array_pop(self->stack);
    fs_iter_free(dir_iter);
  }

  return NULL;
}

char *fs_recursive_iter_next(region_t *region, fs_recursive_iter_t *self) {
  assert(region);
  assert(self);

  region_t *temp_region = self->temp_region;
  region_clear(temp_region);

  char *name = fs_recursive_iter_next_top_name(temp_region, self);
  if (!name) {
    return NULL;
  }

  fs_iter_t *dir_iter = array_top(self->stack);
  path_t *full_path = make_path(temp_region, dir_iter->pathname);
  path_join(full_path, name);

  const char *full_path_string = path_raw_string(full_path);
  if (fs_is_directory(full_path_string) &&
      !fs_is_symlink(full_path_string)) {
    array_push(self->stack, fs_make_iter(full_path_string));
  }

  path_t *relative_path = path_relative(
    temp_region,
    self->path,
    full_path
  );
  return path_into_string(region, relative_path);
}
