#include "index.h"

void record_iter_init(record_iter_t *self, const record_t *record) {
  assert(self);
  assert(record);
  hash_iter_init(&self->hash_iter, record->hash);
}

const hash_entry_t *record_iter_next_entry(record_iter_t *self) {
  assert(self);
  return hash_iter_next_entry(&self->hash_iter);
}

void *record_iter_next_value(record_iter_t *self) {
  assert(self);
  return hash_iter_next_value(&self->hash_iter);
}

void *record_iter_next_key(record_iter_t *self) {
  assert(self);
  return hash_iter_next_key(&self->hash_iter);
}

array_t *record_entries(region_t *region, const record_t *record) {
  assert(region);
  assert(record);
  return hash_entries(region, record->hash);
}

array_t *record_values(region_t *region, const record_t *record) {
  assert(region);
  assert(record);
  return hash_values(region, record->hash);
}

array_t *record_keys(region_t *region, const record_t *record) {
  assert(region);
  assert(record);
  return hash_keys(region, record->hash);
}
