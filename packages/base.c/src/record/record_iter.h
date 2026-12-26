#pragma once

// A record iterator holds pointers into internal hash entries.
// Any mutation of the record invalidates existing iterators and entry pointers.
struct record_iter_t {
  hash_iter_t hash_iter;
};

void record_iter_init(record_iter_t *self, const record_t *record);

const hash_entry_t *record_iter_next_entry(record_iter_t *self);
void *record_iter_next_value(record_iter_t *self);
void *record_iter_next_key(record_iter_t *self);

// Return snapshots in insertion order.
// Any later mutation of the record invalidates the entries, keys, and values
// stored in these arrays as a view of the record.
array_t *record_entries(region_t *region, const record_t *record);
array_t *record_values(region_t *region, const record_t *record);
array_t *record_keys(region_t *region, const record_t *record);
