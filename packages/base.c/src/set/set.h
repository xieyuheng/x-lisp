#pragma once

struct set_t {
  hash_t *hash;
};

set_t *make_set(region_t *region);
region_t *set_region(const set_t *self);
set_t *make_string_set(region_t *region);

void set_put_hash_fn(set_t *self, hash_fn_t *hash_fn);
void set_put_equal_fn(set_t *self, equal_fn_t *equal_fn);

size_t set_size(const set_t *self);
bool set_is_empty(const set_t *self);

bool set_member(const set_t *self, void *value);

// - return true if the value is newly inserted.
// - when absent, stores the value pointer; the pointer must stay valid while in the set.
// - when an equal value is already present, returns false and keeps the existing stored pointer;
//   the input pointer is not retained.
bool set_add(set_t *self, void *value);

bool set_delete(set_t *self, void *value);
void set_clear(set_t *self);
