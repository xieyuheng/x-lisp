#include "index.h"

static bool int_equal(const void *lhs, const void *rhs) {
  return *(const int *) lhs == *(const int *) rhs;
}

static hash_code_t int_hash_code(const void *key) {
  return (hash_code_t) *(const int *) key;
}

int main(void) {
  region_t *region = make_region();
  region_t *values_region = make_region();

  {
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;

    set_t *set = make_set(region);
    assert(set_region(set) == region);
    assert(set_size(set) == 0);
    assert(set_is_empty(set));

    assert(set_add(set, &a));
    assert(set_add(set, &b));
    assert(set_add(set, &c));
    assert(set_size(set) == 3);
    assert(set_member(set, &a));
    assert(set_member(set, &b));
    assert(set_member(set, &c));
    assert(!set_member(set, &d));

    assert(set_delete(set, &b));
    assert(!set_delete(set, &b));
    assert(set_size(set) == 2);

    set_clear(set);
    assert(set_is_empty(set));
  }

  {
    int a = 1;
    int same_a = 1;

    set_t *set = make_set(region);
    set_put_hash_fn(set, int_hash_code);
    set_put_equal_fn(set, int_equal);
    assert(set_add(set, &a));
    assert(!set_add(set, &same_a));
    assert(set_size(set) == 1);

    set_iter_t iter;
    set_iter_init(&iter, set);
    const hash_entry_t *entry = set_iter_next_entry(&iter);
    assert(entry);
    assert(entry->key == &a);
    assert(entry->value == &a);
    assert(set_iter_next_entry(&iter) == NULL);
  }

  {
    int a = 1;
    int b = 2;

    set_t *set = make_set(region);
    assert(set_add(set, &a));
    assert(set_add(set, &b));

    array_t *values = set_values(values_region, set);
    assert(array_region(values) == values_region);
    assert(array_length(values) == 2);
    assert(array_get(values, 0) == &a);
    assert(array_get(values, 1) == &b);
  }

  {
    char *string = string_copy(region, "abc");
    set_t *set = make_string_set(region);
    assert(set_add(set, string));
    assert(set_member(set, (void *) "abc"));
  }

  region_free(values_region);
  region_free(region);
  return 0;
}
