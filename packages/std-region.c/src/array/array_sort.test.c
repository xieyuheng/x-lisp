#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    array_t *array = make_array(region);
    array_push(array, (void *) (uintptr_t) 3);
    array_push(array, (void *) (uintptr_t) 7);
    array_push(array, (void *) (uintptr_t) 8);
    array_push(array, (void *) (uintptr_t) 5);
    array_push(array, (void *) (uintptr_t) 2);
    array_push(array, (void *) (uintptr_t) 1);
    array_push(array, (void *) (uintptr_t) 9);
    array_push(array, (void *) (uintptr_t) 5);
    array_push(array, (void *) (uintptr_t) 4);

    array_sort(array, int_compare_ascending);
    assert((uintptr_t) array_get(array, 0) == 1);
    assert((uintptr_t) array_get(array, 1) == 2);
    assert((uintptr_t) array_get(array, 2) == 3);
    assert((uintptr_t) array_get(array, 3) == 4);
    assert((uintptr_t) array_get(array, 4) == 5);
    assert((uintptr_t) array_get(array, 5) == 5);
    assert((uintptr_t) array_get(array, 6) == 7);
    assert((uintptr_t) array_get(array, 7) == 8);
    assert((uintptr_t) array_get(array, 8) == 9);

    array_sort(array, int_compare_descending);
    assert((uintptr_t) array_get(array, 0) == 9);
    assert((uintptr_t) array_get(array, 1) == 8);
    assert((uintptr_t) array_get(array, 2) == 7);
    assert((uintptr_t) array_get(array, 3) == 5);
    assert((uintptr_t) array_get(array, 4) == 5);
    assert((uintptr_t) array_get(array, 5) == 4);
    assert((uintptr_t) array_get(array, 6) == 3);
    assert((uintptr_t) array_get(array, 7) == 2);
    assert((uintptr_t) array_get(array, 8) == 1);
  }

  {
    array_t *array = make_array(region);
    array_push(array, (void *) "A");
    array_push(array, (void *) "BC");
    array_push(array, (void *) "B");
    array_push(array, (void *) "C");
    array_push(array, (void *) "ABC");
    array_push(array, (void *) "AB");
    array_push(array, (void *) "CB");

    array_sort(array, string_compare_lexical);
    assert(strcmp(array_get(array, 0), "A") == 0);
    assert(strcmp(array_get(array, 1), "AB") == 0);
    assert(strcmp(array_get(array, 2), "ABC") == 0);
    assert(strcmp(array_get(array, 3), "B") == 0);
    assert(strcmp(array_get(array, 4), "BC") == 0);
    assert(strcmp(array_get(array, 5), "C") == 0);
    assert(strcmp(array_get(array, 6), "CB") == 0);
  }

  region_free(region);
  return 0;
}
