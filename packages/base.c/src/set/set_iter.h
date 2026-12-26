#pragma once

// A set iterator holds pointers into internal hash entries.
// Any mutation of the set invalidates existing iterators and entry pointers.
struct set_iter_t {
  hash_iter_t hash_iter;
};

void set_iter_init(set_iter_t *self, const set_t *set);

void *set_iter_next(set_iter_t *self);
const hash_entry_t *set_iter_next_entry(set_iter_t *self);

// Return a snapshot of the set values.
// Any later mutation of the set invalidates the returned array elements.
array_t *set_values(region_t *region, const set_t *set);
