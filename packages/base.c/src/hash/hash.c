#include "index.h"
#include "hash_primes.h"

#define INDEX_REHASH_PERCENTAGE 50
#define LENGTH_REHASH_PERCENTAGE 75

struct hash_t {
  region_t *region;

  size_t prime_index;
  size_t used_indexes_size;
  size_t length;
  hash_entry_t **entries;

  hash_entry_t *first_entry;
  hash_entry_t *last_entry;
  hash_entry_t *free_entry;

  hash_fn_t *hash_fn;
  equal_fn_t *key_equal_fn;
};

size_t hash_key_index(hash_t *self, const void *key) {
  assert(self);

  size_t base = self->hash_fn ? self->hash_fn(key) : (size_t) key;
  size_t limit = hash_primes[self->prime_index];
  return base % limit;
}

hash_t *make_hash(region_t *region) {
  assert(region);

  hash_t *self = region_alloc(region, sizeof(hash_t));
  self->region = region;
  self->prime_index = 0;
  self->used_indexes_size = 0;
  self->length = 0;
  self->entries = region_alloc_zeroed(
    region,
    hash_primes[0] * sizeof(hash_entry_t *)
  );
  self->first_entry = NULL;
  self->last_entry = NULL;
  self->free_entry = NULL;
  self->hash_fn = NULL;
  self->key_equal_fn = NULL;
  return self;
}

region_t *hash_region(const hash_t *self) {
  assert(self);
  return self->region;
}

void hash_put_hash_fn(hash_t *self, hash_fn_t *hash_fn) {
  assert(self);
  self->hash_fn = hash_fn;
}

void hash_put_key_equal_fn(hash_t *self, equal_fn_t *key_equal_fn) {
  assert(self);
  self->key_equal_fn = key_equal_fn;
}

static hash_entry_t *hash_entry_acquire(hash_t *self, void *key, void *value) {
  hash_entry_t *entry = self->free_entry;

  if (entry) {
    self->free_entry = entry->link;
  } else {
    entry = region_alloc(self->region, sizeof(hash_entry_t));
  }

  entry->index = 0;
  entry->key = key;
  entry->value = value;
  entry->prev = NULL;
  entry->next = NULL;
  entry->link = NULL;
  return entry;
}

static void hash_entry_release(hash_t *self, hash_entry_t *entry) {
  assert(self);
  assert(entry);

  entry->index = 0;
  entry->key = NULL;
  entry->value = NULL;
  entry->prev = NULL;
  entry->next = NULL;
  entry->link = self->free_entry;
  self->free_entry = entry;
}

void hash_clear(hash_t *self) {
  assert(self);

  hash_entry_t *entry = self->first_entry;
  while (entry) {
    hash_entry_t *next = entry->next;
    hash_entry_release(self, entry);
    entry = next;
  }

  self->first_entry = NULL;
  self->last_entry = NULL;
  self->length = 0;
  self->used_indexes_size = 0;

  size_t limit = hash_primes[self->prime_index];
  memory_clear(self->entries, limit * sizeof(hash_entry_t *));
}

size_t hash_length(const hash_t *self) {
  assert(self);
  return self->length;
}

bool hash_is_empty(const hash_t *self) {
  assert(self);
  return self->length == 0;
}

static void hash_rehash(hash_t *self, size_t new_prime_index) {
  assert(self);
  assert(new_prime_index < sizeof(hash_primes) / sizeof(hash_primes[0]));

  size_t old_limit = hash_primes[self->prime_index];
  size_t new_limit = hash_primes[new_prime_index];
  hash_entry_t **new_entries = region_alloc_zeroed(
    self->region,
    new_limit * sizeof(hash_entry_t *)
  );

  self->prime_index = new_prime_index;
  self->used_indexes_size = 0;

  for (size_t index = 0; index < old_limit; index++) {
    hash_entry_t *entry = self->entries[index];
    while (entry) {
      hash_entry_t *link = entry->link;
      size_t new_index = hash_key_index(self, entry->key);
      entry->index = new_index;

      hash_entry_t *top_entry = new_entries[new_index];
      if (!top_entry) {
        self->used_indexes_size++;
      }

      entry->link = top_entry;
      new_entries[new_index] = entry;
      entry = link;
    }
  }

  self->entries = new_entries;
}

static bool hash_key_equal(hash_t *self, const void *key1, const void *key2) {
  if (!self->key_equal_fn) {
    return key1 == key2;
  }
  return self->key_equal_fn(key1, key2);
}

hash_entry_t *hash_get_entry(hash_t *self, const void *key) {
  assert(self);

  size_t index = hash_key_index(self, key);
  hash_entry_t *entry = self->entries[index];
  while (entry) {
    if (hash_key_equal(self, entry->key, key)) {
      return entry;
    }
    entry = entry->link;
  }

  return NULL;
}

bool hash_has(hash_t *self, const void *key) {
  return hash_get_entry(self, key) != NULL;
}

void *hash_get(hash_t *self, const void *key) {
  hash_entry_t *entry = hash_get_entry(self, key);
  if (!entry) return NULL;
  return entry->value;
}

static void hash_order_push_entry(hash_t *self, hash_entry_t *entry) {
  if (self->last_entry) {
    self->last_entry->next = entry;
    entry->prev = self->last_entry;
    self->last_entry = entry;
  } else {
    assert(!self->first_entry);
    self->first_entry = entry;
    self->last_entry = entry;
  }
}

static void hash_delete_entry(hash_t *self, hash_entry_t *entry) {
  hash_entry_t **entry_pointer = &(self->entries[entry->index]);
  hash_entry_t *cursor_entry = self->entries[entry->index];
  while (cursor_entry) {
    if (cursor_entry == entry) break;
    entry_pointer = &(cursor_entry->link);
    cursor_entry = cursor_entry->link;
  }

  assert(cursor_entry);
  *entry_pointer = entry->link;
  self->length--;
  if (entry_pointer == &(self->entries[entry->index])) {
    self->used_indexes_size--;
  }

  if (entry->prev && entry->next) {
    entry->prev->next = entry->next;
    entry->next->prev = entry->prev;
  } else if (entry->prev && !entry->next) {
    assert(self->last_entry == entry);
    entry->prev->next = NULL;
    self->last_entry = entry->prev;
  } else if (!entry->prev && entry->next) {
    assert(self->first_entry == entry);
    entry->next->prev = NULL;
    self->first_entry = entry->next;
  } else {
    assert(self->first_entry == entry);
    assert(self->last_entry == entry);
    self->first_entry = NULL;
    self->last_entry = NULL;
  }

  hash_entry_release(self, entry);
}

bool hash_delete(hash_t *self, const void *key) {
  assert(self);

  hash_entry_t *entry = hash_get_entry(self, key);
  if (!entry) return false;

  hash_delete_entry(self, entry);
  return true;
}

static bool hash_is_overload(hash_t *self) {
  size_t limit = hash_primes[self->prime_index];
  return (self->length * 100 >= limit * LENGTH_REHASH_PERCENTAGE) ||
         (self->used_indexes_size * 100 >= limit * INDEX_REHASH_PERCENTAGE);
}

bool hash_insert(hash_t *self, void *key, void *value) {
  assert(self);

  if (hash_is_overload(self)) {
    hash_rehash(self, self->prime_index + 1);
  }

  size_t index = hash_key_index(self, key);
  hash_entry_t *entry = self->entries[index];
  while (entry) {
    if (hash_key_equal(self, entry->key, key)) {
      return false;
    }
    entry = entry->link;
  }

  hash_entry_t *top_entry = self->entries[index];
  hash_entry_t *new_entry = hash_entry_acquire(self, key, value);
  new_entry->index = index;
  new_entry->link = top_entry;
  self->entries[index] = new_entry;

  if (!top_entry) {
    self->used_indexes_size++;
  }

  self->length++;
  hash_order_push_entry(self, new_entry);
  return true;
}

void hash_put(hash_t *self, void *key, void *value) {
  assert(self);

  hash_entry_t *entry = hash_get_entry(self, key);
  if (entry) {
    entry->value = value;
    return;
  }

  assert(hash_insert(self, key, value));
}

const hash_entry_t *hash_first_entry(const hash_t *self) {
  assert(self);
  return self->first_entry;
}

void hash_report(const hash_t *self) {
  assert(self);

  size_t limit = hash_primes[self->prime_index];
  printf("[hash_report] start: %p\n", (void *) self);
  printf("[hash_report] length percentage : %zu\n", self->length * 100 / limit);
  printf("[hash_report] index  percentage : %zu\n", self->used_indexes_size * 100 / limit);
  printf("[hash_report] prime index : %zu\n", self->prime_index);
  printf("[hash_report] prime     : %zu\n", limit);
  printf("[hash_report] used idx: %zu\n", self->used_indexes_size);
  printf("[hash_report] length  : %zu\n", self->length);

  size_t max_chain = 0;
  for (size_t i = 0; i < limit; i++) {
    hash_entry_t *entry = self->entries[i];
    size_t length = 0;
    while (entry) {
      entry = entry->link;
      length++;
    }
    if (length > max_chain) {
      max_chain = length;
    }
  }

  printf("[hash_report] max_chain  : %zu\n", max_chain);
  printf("[hash_report] end\n");
}
