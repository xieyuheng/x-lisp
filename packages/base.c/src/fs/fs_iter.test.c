#include "index.h"

int main(void) {
  region_t *region = make_region();
  fs_iter_t *iter = fs_make_iter(".");
  char *name = fs_iter_next(region, iter);
  assert(name);
  fs_iter_free(iter);
  region_free(region);
  return 0;
}
