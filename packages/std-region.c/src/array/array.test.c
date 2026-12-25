#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    array_t *array = make_array(region);
    assert(array);
    assert(array_region(array) == region);
    assert(array_length(array) == 0);
    assert(array_is_empty(array));

    void *a = (void *) (uintptr_t) 1;
    void *b = (void *) (uintptr_t) 2;
    void *c = (void *) (uintptr_t) 3;

    array_push(array, a);
    array_push(array, b);
    array_push(array, c);
    assert(array_length(array) == 3);
    assert(array_get(array, 0) == a);
    assert(array_get(array, 1) == b);
    assert(array_get(array, 2) == c);
    assert(array_pick(array, 0) == c);
    assert(array_pick(array, 1) == b);
    assert(array_pick(array, 2) == a);
    assert(array_top(array) == c);
    assert(array_pop(array) == c);
    assert(array_pop(array) == b);
    assert(array_pop(array) == a);
    assert(array_is_empty(array));
  }

  {
    array_t *array = make_array(region);
    void *a = (void *) (uintptr_t) 1;
    void *b = (void *) (uintptr_t) 2;
    void *c = (void *) (uintptr_t) 3;

    array_push_front(array, a);
    array_push_front(array, b);
    array_push_front(array, c);
    assert(array_length(array) == 3);
    assert(array_get(array, 0) == c);
    assert(array_get(array, 1) == b);
    assert(array_get(array, 2) == a);
    assert(array_pop_front(array) == c);
    assert(array_pop_front(array) == b);
    assert(array_pop_front(array) == a);
    assert(array_is_empty(array));
  }

  {
    array_t *array = make_array(region);
    for (size_t i = 0; i < 100; i++) {
      array_push(array, (void *) (uintptr_t) (i + 1));
    }

    assert(array_length(array) == 100);
    for (size_t i = 0; i < 100; i++) {
      assert((uintptr_t) array_get(array, i) == i + 1);
    }

    array_clear(array);
    assert(array_is_empty(array));
    array_push(array, (void *) (uintptr_t) 123);
    assert(array_length(array) == 1);
    assert((uintptr_t) array_get(array, 0) == 123);
  }

  {
    array_t *array = make_array(region);
    array_push(array, (void *) (uintptr_t) 1);
    array_push(array, (void *) (uintptr_t) 2);
    array_push(array, (void *) (uintptr_t) 3);

    array_reverse(array);
    assert((uintptr_t) array_get(array, 0) == 3);
    assert((uintptr_t) array_get(array, 1) == 2);
    assert((uintptr_t) array_get(array, 2) == 1);

    array_swap(array, 0, 2);
    assert((uintptr_t) array_get(array, 0) == 1);
    assert((uintptr_t) array_get(array, 2) == 3);

    array_put(array, 1, (void *) (uintptr_t) 9);
    assert((uintptr_t) array_get(array, 1) == 9);
  }

  region_free(region);
  return 0;
}
