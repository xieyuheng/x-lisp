#pragma once

struct record_iter_t {
  hash_iter_t hash_iter;
};

void record_iter_init(record_iter_t *self, const record_t *record);

const hash_entry_t *record_iter_next_entry(record_iter_t *self);
void *record_iter_next_value(record_iter_t *self);
void *record_iter_next_key(record_iter_t *self);

array_t *record_entries(region_t *region, const record_t *record);
array_t *record_values(region_t *region, const record_t *record);
array_t *record_keys(region_t *region, const record_t *record);
