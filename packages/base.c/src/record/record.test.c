#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    int v1 = 10;
    int v2 = 20;
    int v3 = 30;

    record_t *record = make_record(region);
    assert(record_region(record) == region);
    assert(record_length(record) == 0);
    assert(record_is_empty(record));

    assert(record_insert(record, "k1", &v1));
    assert(record_insert(record, "k2", &v2));
    assert(record_length(record) == 2);

    assert(record_has(record, "k1"));
    assert(record_get(record, "k1") == &v1);
    assert(record_get_entry(record, "k2")->value == &v2);

    assert(!record_insert(record, "k1", &v3));
    assert(record_get(record, "k1") == &v1);

    record_put(record, "k1", &v3);
    assert(record_get(record, "k1") == &v3);

    assert(record_delete(record, "k2"));
    assert(!record_has(record, "k2"));
    assert(record_length(record) == 1);

    record_clear(record);
    assert(record_length(record) == 0);
    assert(record_is_empty(record));
  }

  {
    int v1 = 10;
    int v2 = 20;
    int v3 = 30;

    record_t *record = make_record(region);
    assert(record_insert(record, "k1", &v1));

    hash_entry_t *before = record_get_entry(record, "k1");
    char *copied_key = before->key;

    region_t *temp_region = make_region();
    char *temp_key = string_copy(temp_region, "k1");
    record_put(record, temp_key, &v2);
    region_free(temp_region);

    assert(record_get(record, "k1") == &v2);
    assert(record_get_entry(record, "k1")->key == copied_key);

    temp_region = make_region();
    temp_key = string_copy(temp_region, "k3");
    record_put(record, temp_key, &v3);
    region_free(temp_region);

    assert(record_has(record, "k3"));
    assert(record_get(record, "k3") == &v3);
  }

  region_free(region);
  return 0;
}
