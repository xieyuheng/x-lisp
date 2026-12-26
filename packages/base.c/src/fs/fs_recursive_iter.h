#pragma once

struct fs_recursive_iter_t {
  // `self` is allocated from `self_region`.
  region_t *self_region;
  // Per-call temporary allocations, cleared at the start of each next call.
  region_t *temp_region;
  // Stack of fs_iter_t *, one per active directory.
  array_t *stack;
  // Base path used to compute returned relative paths.
  path_t *path;
};

fs_recursive_iter_t *fs_make_recursive_iter(const char *pathname);
void fs_recursive_iter_free(fs_recursive_iter_t *self);

// Returned strings are allocated in `region`; use region_mark/region_rewind
// around calls when results are only needed temporarily.
char *fs_recursive_iter_next(region_t *region, fs_recursive_iter_t *self);
