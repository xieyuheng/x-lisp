#include "index.h"

static bool int_equal(const void *lhs, const void *rhs) {
  return *(const int *) lhs == *(const int *) rhs;
}

int main(void) {
  region_t *region = make_region();
  region_t *copy_region = make_region();

  {
    int a = 1;
    int b = 2;
    int c = 3;

    list_t *list = make_list(region);
    assert(list_region(list) == region);
    assert(list_length(list) == 0);
    assert(list_is_empty(list));

    list_push(list, &a);
    list_push(list, &b);
    list_push(list, &c);
    assert(list_length(list) == 3);
    assert(list_first(list) == &a);
    assert(list_last(list) == &c);
    assert(list_get(list, 0) == &a);
    assert(list_get(list, 1) == &b);
    assert(list_get(list, 2) == &c);
    assert(list_get(list, 3) == NULL);

    assert(list_pop(list) == &c);
    assert(list_pop_front(list) == &a);
    assert(list_length(list) == 1);
    assert(list_first(list) == &b);
    assert(list_last(list) == &b);
    assert(list_pop(list) == &b);
    assert(list_is_empty(list));
  }

  {
    int a = 1;
    int b = 2;
    int c = 3;

    list_t *list = make_list(region);
    list_push_front(list, &a);
    list_push_front(list, &b);
    list_push_front(list, &c);
    assert(list_first(list) == &c);
    assert(list_last(list) == &a);
    assert(list_pop_front(list) == &c);
    assert(list_pop_front(list) == &b);
    assert(list_pop_front(list) == &a);
    assert(list_pop(list) == NULL);
    assert(list_pop_front(list) == NULL);
  }

  {
    int a = 1;
    int same_a = 1;
    int b = 2;

    list_t *list = make_list(region);
    list_put_equal_fn(list, int_equal);

    list_push(list, &a);
    const list_node_t *node_a = list_first_node(list);

    assert(list_member(list, &same_a));
    assert(list_find(list, &same_a) == &a);

    assert(list_remove(list, &same_a));
    assert(list_is_empty(list));

    list_push(list, &b);
    assert(list_first_node(list) == node_a);

    const list_node_t *node_b = list_first_node(list);
    assert(list_pop(list) == &b);
    list_push(list, &a);
    assert(list_first_node(list) == node_b);

    for (size_t i = 0; i < 100; i++) {
      list_push(list, (void *) (uintptr_t) (i + 1));
      if (i == 0) {
        node_a = list_first_node(list);
      } else {
        assert(list_first_node(list) == node_a);
      }
      assert((uintptr_t) list_pop(list) == i + 1);
    }

    list_clear(list);
    assert(list_is_empty(list));
    list_push(list, &a);
    assert(list_length(list) == 1);
  }

  {
    int a = 1;
    int b = 2;
    int c = 3;

    list_t *list = make_list(region);
    list_push(list, &a);
    list_push(list, &b);
    list_push(list, &c);

    list_t *copy = list_copy(copy_region, list);
    assert(list_region(copy) == copy_region);
    assert(list_length(copy) == 3);
    assert(list_get(copy, 0) == &a);
    assert(list_get(copy, 1) == &b);
    assert(list_get(copy, 2) == &c);

    list_t *reversed = list_copy_reversed(copy_region, list);
    assert(list_get(reversed, 0) == &c);
    assert(list_get(reversed, 1) == &b);
    assert(list_get(reversed, 2) == &a);
  }

  {
    array_t *array = make_array(region);
    array_push(array, (void *) (uintptr_t) 7);
    array_push(array, (void *) (uintptr_t) 8);
    array_push(array, (void *) (uintptr_t) 9);

    list_t *list = list_from_array(region, array);
    assert(list_length(list) == 3);
    assert((uintptr_t) list_get(list, 0) == 7);
    assert((uintptr_t) list_get(list, 1) == 8);
    assert((uintptr_t) list_get(list, 2) == 9);
  }

  region_free(copy_region);
  region_free(region);
  return 0;
}
