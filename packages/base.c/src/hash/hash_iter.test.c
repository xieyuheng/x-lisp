#include "index.h"

int main(void) {
  region_t *region = make_region();
  region_t *dest_region = make_region();

  hash_t *hash = make_hash(region);
  hash_put_hash_fn(hash, (hash_fn_t *) string_hash_code);
  hash_put_key_equal_fn(hash, (equal_fn_t *) string_equal);

  char *keys[4] = {
    string_copy(region, "DEADBEEF"),
    string_copy(region, "ABADCAFE"),
    string_copy(region, "C0DEDBAD"),
    string_copy(region, "DEADF00D"),
  };
  char *values[4] = {
    string_copy(region, "dead beef"),
    string_copy(region, "a bad cafe"),
    string_copy(region, "coded bad"),
    string_copy(region, "dead food"),
  };

  for (size_t i = 0; i < 4; i++) {
    assert(hash_insert(hash, keys[i], values[i]));
  }
  assert(hash_length(hash) == 4);

  {
    array_t *keys_again = hash_keys(dest_region, hash);
    assert(array_region(keys_again) == dest_region);
    assert(array_length(keys_again) == 4);
    for (size_t i = 0; i < 4; i++) {
      assert(array_get(keys_again, i) == keys[i]);
    }
  }

  {
    array_t *values_again = hash_values(dest_region, hash);
    assert(array_region(values_again) == dest_region);
    assert(array_length(values_again) == 4);
    for (size_t i = 0; i < 4; i++) {
      assert(array_get(values_again, i) == values[i]);
    }
  }

  {
    array_t *entries = hash_entries(dest_region, hash);
    assert(array_region(entries) == dest_region);
    assert(array_length(entries) == 4);
    for (size_t i = 0; i < 4; i++) {
      hash_entry_t *entry = array_get(entries, i);
      assert(entry->key == keys[i]);
      assert(entry->value == values[i]);
    }
  }

  {
    hash_iter_t iter;
    hash_iter_init(&iter, hash);

    for (size_t i = 0; i < 4; i++) {
      const hash_entry_t *entry = hash_iter_next_entry(&iter);
      assert(entry);
      assert(entry->key == keys[i]);
      assert(entry->value == values[i]);
    }
    assert(hash_iter_next_entry(&iter) == NULL);
  }

  {
    hash_iter_t iter;
    hash_iter_init(&iter, hash);

    for (size_t i = 0; i < 4; i++) {
      char *key = hash_iter_next_key(&iter);
      assert(string_equal(key, keys[i]));
    }
    assert(hash_iter_next_key(&iter) == NULL);
  }

  {
    hash_iter_t iter;
    hash_iter_init(&iter, hash);

    for (size_t i = 0; i < 4; i++) {
      char *value = hash_iter_next_value(&iter);
      assert(string_equal(value, values[i]));
    }
    assert(hash_iter_next_value(&iter) == NULL);
  }

  hash_clear(hash);
  assert(hash_length(hash) == 0);

  region_free(dest_region);
  region_free(region);
  return 0;
}
