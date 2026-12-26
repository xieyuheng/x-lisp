#include "index.h"

int main(void) {
  region_t *region = make_region();

  char *pathname = string_copy(region, ".");
  fs_iter_t *iter = fs_make_iter(pathname);
  assert(iter->pathname != pathname);
  assert(string_equal(iter->pathname, "."));

  // The iterator must own its pathname copy.
  region_clear(region);

  char *name = fs_iter_next(region, iter);
  assert(name);

  fs_iter_free(iter);
  region_free(region);
  return 0;
}
