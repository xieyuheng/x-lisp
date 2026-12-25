#include "index.h"

int main(void) {
  region_t *region = make_region();
  list_t *list = make_list(region);

  list_iter_t iter;
  list_iter_init(&iter, list);
  assert(list_iter_next(&iter) == NULL);

  list_push(list, (void *) (uintptr_t) 1);
  list_push(list, (void *) (uintptr_t) 2);
  list_push(list, (void *) (uintptr_t) 3);

  list_iter_init(&iter, list);
  assert((uintptr_t) list_iter_next(&iter) == 1);
  assert((uintptr_t) list_iter_next(&iter) == 2);
  assert((uintptr_t) list_iter_next(&iter) == 3);
  assert(list_iter_next(&iter) == NULL);

  region_free(region);
  return 0;
}
