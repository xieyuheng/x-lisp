#include "index.h"

int main(void) {
  region_t *region = make_region();
  set_t *set = make_set(region);

  set_iter_t iter;
  set_iter_init(&iter, set);
  assert(set_iter_next(&iter) == NULL);

  assert(set_add(set, (void *) (uintptr_t) 1));
  assert(set_add(set, (void *) (uintptr_t) 2));
  assert(set_add(set, (void *) (uintptr_t) 3));

  set_iter_init(&iter, set);
  assert((uintptr_t) set_iter_next(&iter) == 1);
  assert((uintptr_t) set_iter_next(&iter) == 2);
  assert((uintptr_t) set_iter_next(&iter) == 3);
  assert(set_iter_next(&iter) == NULL);

  region_free(region);
  return 0;
}
