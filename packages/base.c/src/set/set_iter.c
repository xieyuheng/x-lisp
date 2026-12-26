#include "index.h"

void set_iter_init(set_iter_t *self, const set_t *set) {
  assert(self);
  assert(set);
  hash_iter_init(&self->hash_iter, set->hash);
}

void *set_iter_next(set_iter_t *self) {
  assert(self);
  return hash_iter_next_value(&self->hash_iter);
}

const hash_entry_t *set_iter_next_entry(set_iter_t *self) {
  assert(self);
  return hash_iter_next_entry(&self->hash_iter);
}

array_t *set_values(region_t *region, const set_t *set) {
  assert(region);
  assert(set);
  return hash_values(region, set->hash);
}
