#pragma once

struct fs_recursive_iter_t {
  region_t *local_region;
  array_t *stack;
  path_t *path;
};

fs_recursive_iter_t *fs_make_recursive_iter(const char *pathname);
void fs_recursive_iter_free(fs_recursive_iter_t *self);

char *fs_recursive_iter_next(region_t *region, fs_recursive_iter_t *self);
