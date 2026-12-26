#include "index.h"

set_t *make_set(region_t *region) {
  assert(region);

  set_t *self = region_alloc(region, sizeof(set_t));
  self->hash = make_hash(region);
  return self;
}

region_t *set_region(const set_t *self) {
  assert(self);
  return hash_region(self->hash);
}

void set_put_hash_fn(set_t *self, hash_fn_t *hash_fn) {
  assert(self);
  hash_put_hash_fn(self->hash, hash_fn);
}

void set_put_equal_fn(set_t *self, equal_fn_t *equal_fn) {
  assert(self);
  hash_put_key_equal_fn(self->hash, equal_fn);
}

set_t *make_string_set(region_t *region) {
  set_t *self = make_set(region);
  set_put_hash_fn(self, (hash_fn_t *) string_hash_code);
  set_put_equal_fn(self, (equal_fn_t *) string_equal);
  return self;
}

size_t set_size(const set_t *self) {
  assert(self);
  return hash_length(self->hash);
}

bool set_is_empty(const set_t *self) {
  assert(self);
  return hash_is_empty(self->hash);
}

bool set_add(set_t *self, void *value) {
  assert(self);
  return hash_insert(self->hash, value, value);
}

bool set_member(const set_t *self, void *value) {
  assert(self);
  return hash_has(self->hash, value);
}

bool set_delete(set_t *self, void *value) {
  assert(self);
  return hash_delete(self->hash, value);
}

void set_clear(set_t *self) {
  assert(self);
  hash_clear(self->hash);
}

