#pragma once

// Entry pointers are internal and are invalidated by any hash mutation.
struct hash_entry_t {
  size_t index;
  void *key;
  void *value;

  // - double-linked list to record insertion order.
  hash_entry_t *prev;
  hash_entry_t *next;

  // - single-linked list to resolve hash collision.
  hash_entry_t *link;
};

hash_t *make_hash(region_t *region);
region_t *hash_region(const hash_t *self);

// Releases all entries to the internal free list. Stored keys and values are
// not freed; their lifetimes belong to the caller.
void hash_clear(hash_t *self);

size_t hash_key_index(hash_t *self, const void *key);

void hash_put_hash_fn(hash_t *self, hash_fn_t *hash_fn);
void hash_put_key_equal_fn(hash_t *self, equal_fn_t *key_equal_fn);

size_t hash_length(const hash_t *self);
bool hash_is_empty(const hash_t *self);

bool hash_has(hash_t *self, const void *key);
void *hash_get(hash_t *self, const void *key);

// Returned entry pointer is internal and is invalidated by hash mutations.
hash_entry_t *hash_get_entry(hash_t *self, const void *key);

// - return true if inserted.
// - does not copy key or value; stores the pointers only when inserted.
// - key and value must stay valid until removed or hash_clear is called.
// - key contents must not change while stored in the hash.
// - mutating the hash invalidates existing iterators and entry pointers.
bool hash_insert(hash_t *self, void *key, void *value);

// - insert or update value.
// - when inserting, does not copy key or value; the same lifetime rules as
//   hash_insert apply.
// - when updating, keeps the existing key, so callers can use a temporary key
//   to update a value without extending that key's lifetime.
// - mutating the hash invalidates existing iterators and entry pointers.
void hash_put(hash_t *self, void *key, void *value);

bool hash_delete(hash_t *self, const void *key);

// Returned entry pointer is internal and is invalidated by hash mutations.
const hash_entry_t *hash_first_entry(const hash_t *self);

void hash_report(const hash_t *self);
