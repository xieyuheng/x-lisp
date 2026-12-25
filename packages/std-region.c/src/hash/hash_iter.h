#pragma once

struct hash_iter_t {
  const hash_t *hash;
  const hash_entry_t *entry;
};

void hash_iter_init(hash_iter_t *self, const hash_t *hash);

const hash_entry_t *hash_iter_next_entry(hash_iter_t *self);
void *hash_iter_next_value(hash_iter_t *self);
void *hash_iter_next_key(hash_iter_t *self);

array_t *hash_entries(region_t *region, const hash_t *hash);
array_t *hash_values(region_t *region, const hash_t *hash);
array_t *hash_keys(region_t *region, const hash_t *hash);
