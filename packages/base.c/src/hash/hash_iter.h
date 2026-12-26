#pragma once

// A hash iterator holds pointers into internal hash entries.
// Any mutation of the hash invalidates existing iterators and entry pointers.
struct hash_iter_t {
  const hash_t *hash;
  const hash_entry_t *entry;
};

void hash_iter_init(hash_iter_t *self, const hash_t *hash);

const hash_entry_t *hash_iter_next_entry(hash_iter_t *self);
void *hash_iter_next_value(hash_iter_t *self);
void *hash_iter_next_key(hash_iter_t *self);

// Return snapshots in insertion order.
// Any later mutation of the hash invalidates the entries, keys, and values
// stored in these arrays as a view of the hash.
array_t *hash_entries(region_t *region, const hash_t *hash);
array_t *hash_values(region_t *region, const hash_t *hash);
array_t *hash_keys(region_t *region, const hash_t *hash);
