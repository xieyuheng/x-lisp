#include "index.h"

record_t *make_record(region_t *region) {
  assert(region);

  record_t *self = region_alloc(region, sizeof(record_t));
  self->hash = make_hash(region);
  hash_put_hash_fn(self->hash, (hash_fn_t *) string_hash_code);
  hash_put_key_equal_fn(self->hash, (equal_fn_t *) string_equal);
  return self;
}

region_t *record_region(const record_t *self) {
  assert(self);
  return hash_region(self->hash);
}

void record_clear(record_t *self) {
  assert(self);
  hash_clear(self->hash);
}

size_t record_length(const record_t *self) {
  assert(self);
  return hash_length(self->hash);
}

bool record_is_empty(const record_t *self) {
  assert(self);
  return hash_is_empty(self->hash);
}

bool record_has(record_t *self, const char *key) {
  assert(self);
  assert(key);
  return hash_has(self->hash, key);
}

void *record_get(record_t *self, const char *key) {
  assert(self);
  assert(key);
  return hash_get(self->hash, key);
}

hash_entry_t *record_get_entry(record_t *self, const char *key) {
  assert(self);
  assert(key);
  return hash_get_entry(self->hash, key);
}

bool record_insert(record_t *self, const char *key, void *value) {
  assert(self);
  assert(key);

  if (hash_get_entry(self->hash, key)) {
    return false;
  }

  char *copied_key = string_copy(record_region(self), key);
  assert(hash_insert(self->hash, copied_key, value));
  return true;
}

void record_insert_or_fail(record_t *self, const char *key, void *value) {
  assert(record_insert(self, key, value));
}

void record_put(record_t *self, const char *key, void *value) {
  assert(self);
  assert(key);

  hash_entry_t *entry = hash_get_entry(self->hash, key);
  if (entry) {
    entry->value = value;
    return;
  }

  char *copied_key = string_copy(record_region(self), key);
  assert(hash_insert(self->hash, copied_key, value));
}

bool record_delete(record_t *self, const char *key) {
  assert(self);
  assert(key);
  return hash_delete(self->hash, key);
}

