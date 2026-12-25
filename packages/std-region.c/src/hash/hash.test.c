#include "index.h"
#include <stdlib.h>

int main(void) {
  region_t *region = make_region();

  {
    hash_t *hash = make_hash(region);
    assert(hash_region(hash) == region);
    assert(hash_length(hash) == 0);
    assert(hash_is_empty(hash));

    int k1 = 1;
    int k2 = 2;
    int k3 = 3;
    int k4 = 4;
    int v1 = 10;
    int v2 = 20;
    int v3 = 30;
    int v4 = 40;

    assert(hash_insert(hash, &k1, &v1));
    assert(hash_insert(hash, &k2, &v2));
    assert(hash_insert(hash, &k3, &v3));
    assert(hash_length(hash) == 3);

    assert(hash_get(hash, &k1) == &v1);
    assert(hash_get(hash, &k2) == &v2);
    assert(hash_get(hash, &k3) == &v3);

    assert(!hash_insert(hash, &k2, &v4));
    assert(hash_get(hash, &k2) == &v2);

    hash_put(hash, &k2, &v4);
    assert(hash_get(hash, &k2) == &v4);

    hash_put(hash, &k4, &v4);
    assert(hash_length(hash) == 4);
    assert(hash_get(hash, &k4) == &v4);

    assert(hash_delete(hash, &k2));
    assert(!hash_has(hash, &k2));
    assert(hash_length(hash) == 3);

    hash_clear(hash);
    assert(hash_length(hash) == 0);
    assert(hash_is_empty(hash));
  }

  {
    hash_t *hash = make_hash(region);
    int a = 1;
    int b = 2;

    assert(hash_insert(hash, &a, &a));
    hash_entry_t *entry = hash_get_entry(hash, &a);
    assert(entry);

    assert(hash_delete(hash, &a));
    assert(hash_insert(hash, &b, &b));
    assert(hash_get_entry(hash, &b) == entry);

    hash_clear(hash);
  }

  {
    region_t *big_region = make_region();
    hash_t *hash = make_hash(big_region);
    size_t length = 1000 * 1000;

    for (size_t i = 0; i < length; i++) {
      hash_insert(hash, (void *) i, (void *) i);
    }

    for (size_t i = 0; i < length; i++) {
      assert(hash_get(hash, (void *) i) == (void *) i);
    }

    hash_report(hash);
    region_free(big_region);
  }

  {
    region_t *big_region = make_region();
    hash_t *hash = make_hash(big_region);
    size_t length = 1000 * 1000;

    for (size_t i = 0; i < length; i++) {
      hash_insert(hash, (void *) (uint64_t) rand(), (void *) i);
    }

    hash_report(hash);
    region_free(big_region);
  }

  {
    hash_t *hash = make_hash(region);
    hash_put_hash_fn(hash, (hash_fn_t *) string_hash_code);
    hash_put_key_equal_fn(hash, (equal_fn_t *) string_equal);

    char *key = string_copy(region, "DEADBEEF");
    char *value1 = string_copy(region, "dead beef");
    char *value2 = string_copy(region, "foo");

    assert(hash_insert(hash, key, value1));
    assert(hash_insert(
      hash,
      string_copy(region, "ABADCAFE"),
      string_copy(region, "a bad cafe")
    ));
    assert(hash_length(hash) == 2);
    assert(string_equal(hash_get(hash, "DEADBEEF"), "dead beef"));

    region_t *temp_region = make_region();
    char *temp_key = string_copy(temp_region, "DEADBEEF");

    assert(!hash_insert(hash, temp_key, value2));
    assert(hash_get(hash, "DEADBEEF") == value1);

    hash_put(hash, temp_key, value2);
    assert(hash_get(hash, "DEADBEEF") == value2);
    assert(hash_get_entry(hash, "DEADBEEF")->key == key);

    region_free(temp_region);

    assert(string_equal(hash_get(hash, "DEADBEEF"), "foo"));
    assert(hash_delete(hash, "DEADBEEF"));
    assert(!hash_has(hash, "DEADBEEF"));
    hash_clear(hash);
  }

  region_free(region);
  return 0;
}
