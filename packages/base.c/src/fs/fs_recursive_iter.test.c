#include "index.h"

int main(void) {
  region_t *region = make_region();
  fs_recursive_iter_t *iter = fs_make_recursive_iter(".");

  size_t count = 0;
  char *name = fs_recursive_iter_next(region, iter);
  while (name) {
    count++;
    name = fs_recursive_iter_next(region, iter);
  }
  assert(count > 0);

  fs_recursive_iter_free(iter);
  region_free(region);
  return 0;
}
