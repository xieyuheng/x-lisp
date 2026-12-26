#include "index.h"

int main(void) {
  region_t *region = make_region();
  region_t *dest_region = make_region();
  record_t *record = make_record(region);

  char *keys[4] = {
    string_copy(region, "k1"),
    string_copy(region, "k2"),
    string_copy(region, "k3"),
    string_copy(region, "k4"),
  };
  char *values[4] = {
    string_copy(region, "v1"),
    string_copy(region, "v2"),
    string_copy(region, "v3"),
    string_copy(region, "v4"),
  };

  for (size_t i = 0; i < 4; i++) {
    assert(record_insert(record, keys[i], values[i]));
  }

  {
    array_t *keys_again = record_keys(dest_region, record);
    assert(array_region(keys_again) == dest_region);
    assert(array_length(keys_again) == 4);
    for (size_t i = 0; i < 4; i++) {
      assert(string_equal(array_get(keys_again, i), keys[i]));
    }
  }

  {
    array_t *values_again = record_values(dest_region, record);
    assert(array_region(values_again) == dest_region);
    assert(array_length(values_again) == 4);
    for (size_t i = 0; i < 4; i++) {
      assert(array_get(values_again, i) == values[i]);
    }
  }

  {
    array_t *entries = record_entries(dest_region, record);
    assert(array_region(entries) == dest_region);
    assert(array_length(entries) == 4);
    for (size_t i = 0; i < 4; i++) {
      hash_entry_t *entry = array_get(entries, i);
      assert(string_equal(entry->key, keys[i]));
      assert(entry->value == values[i]);
    }
  }

  {
    record_iter_t iter;
    record_iter_init(&iter, record);

    for (size_t i = 0; i < 4; i++) {
      const hash_entry_t *entry = record_iter_next_entry(&iter);
      assert(entry);
      assert(string_equal(entry->key, keys[i]));
      assert(entry->value == values[i]);
    }
    assert(record_iter_next_entry(&iter) == NULL);
  }

  {
    record_iter_t iter;
    record_iter_init(&iter, record);

    for (size_t i = 0; i < 4; i++) {
      char *key = record_iter_next_key(&iter);
      assert(string_equal(key, keys[i]));
    }
    assert(record_iter_next_key(&iter) == NULL);
  }

  {
    record_iter_t iter;
    record_iter_init(&iter, record);

    for (size_t i = 0; i < 4; i++) {
      char *value = record_iter_next_value(&iter);
      assert(value == values[i]);
    }
    assert(record_iter_next_value(&iter) == NULL);
  }

  record_clear(record);
  assert(record_length(record) == 0);

  region_free(dest_region);
  region_free(region);
  return 0;
}
