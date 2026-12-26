#pragma once

struct fs_iter_t {
  os_dir_t *dir;
  char *pathname;
};

fs_iter_t *fs_make_iter(const char *pathname);
void fs_iter_free(fs_iter_t *self);

// Returned strings are allocated in `region`; use region_mark/region_rewind
// around calls when results are only needed temporarily.
char *fs_iter_next(region_t *region, fs_iter_t *self);
