#pragma once

struct record_t {
  hash_t *hash;
};

record_t *make_record(region_t *region);
region_t *record_region(const record_t *self);

void record_clear(record_t *self);

size_t record_length(const record_t *self);
bool record_is_empty(const record_t *self);

bool record_has(record_t *self, const char *key);
void *record_get(record_t *self, const char *key);
hash_entry_t *record_get_entry(record_t *self, const char *key);

// - return true if a new entry is inserted.
// - when absent, stores a region-owned copy of the key string.
// - when present, returns false and does not retain the input key.
bool record_insert(record_t *self, const char *key, void *value);
void record_insert_or_fail(record_t *self, const char *key, void *value);

// - insert or update value.
// - when absent, stores a region-owned copy of the key string.
// - when present, updates only the value and keeps the existing stored key.
// - the input key is only used for lookup and is never retained.
void record_put(record_t *self, const char *key, void *value);

bool record_delete(record_t *self, const char *key);
