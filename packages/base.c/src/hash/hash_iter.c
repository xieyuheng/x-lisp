#include "index.h"

void hash_iter_init(hash_iter_t *self, const hash_t *hash) {
  assert(self);
  assert(hash);

  self->hash = hash;
  self->entry = hash_first_entry(hash);
}

const hash_entry_t *hash_iter_next_entry(hash_iter_t *self) {
  assert(self);

  if (!self->entry) return NULL;

  const hash_entry_t *entry = self->entry;
  self->entry = self->entry->next;
  return entry;
}

void *hash_iter_next_value(hash_iter_t *self) {
  const hash_entry_t *entry = hash_iter_next_entry(self);
  if (!entry) return NULL;
  return entry->value;
}

void *hash_iter_next_key(hash_iter_t *self) {
  const hash_entry_t *entry = hash_iter_next_entry(self);
  if (!entry) return NULL;
  return entry->key;
}

array_t *hash_entries(region_t *region, const hash_t *hash) {
  assert(region);
  assert(hash);

  array_t *entries = make_array(region);
  hash_iter_t iter;
  hash_iter_init(&iter, hash);

  const hash_entry_t *entry = hash_iter_next_entry(&iter);
  while (entry) {
    array_push(entries, (void *) entry);
    entry = hash_iter_next_entry(&iter);
  }

  return entries;
}

array_t *hash_values(region_t *region, const hash_t *hash) {
  assert(region);
  assert(hash);

  array_t *values = make_array(region);
  hash_iter_t iter;
  hash_iter_init(&iter, hash);

  const hash_entry_t *entry = hash_iter_next_entry(&iter);
  while (entry) {
    array_push(values, entry->value);
    entry = hash_iter_next_entry(&iter);
  }

  return values;
}

array_t *hash_keys(region_t *region, const hash_t *hash) {
  assert(region);
  assert(hash);

  array_t *keys = make_array(region);
  hash_iter_t iter;
  hash_iter_init(&iter, hash);

  const hash_entry_t *entry = hash_iter_next_entry(&iter);
  while (entry) {
    array_push(keys, entry->key);
    entry = hash_iter_next_entry(&iter);
  }

  return keys;
}
