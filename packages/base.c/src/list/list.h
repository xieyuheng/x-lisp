#pragma once

// double linked list.
//
// Values are stored as raw pointers and are not copied; the caller owns them.
// Mutating the list invalidates pointers into its internal node storage.

list_t *make_list(region_t *region);
region_t *list_region(const list_t *self);

void list_clear(list_t *self);
void list_put_equal_fn(list_t *self, equal_fn_t *equal_fn);

list_t *list_copy(region_t *region, const list_t *self);
list_t *list_copy_reversed(region_t *region, const list_t *self);

size_t list_length(const list_t *self);
bool list_is_empty(const list_t *self);
bool list_member(const list_t *self, const void *value);
bool list_remove(list_t *self, const void *value);

void *list_find(list_t *self, const void *value);

struct list_node_t {
  list_node_t *prev;
  list_node_t *next;
  void *value;
};

// Node pointers are internal and are invalidated by list mutations.
const list_node_t *list_first_node(const list_t *self);
const list_node_t *list_last_node(const list_t *self);

void *list_first(const list_t *self);
void *list_last(const list_t *self);

void list_push(list_t *self, void *value);
void *list_pop(list_t *self);

void list_push_front(list_t *self, void *value);
void *list_pop_front(list_t *self);

void *list_get(const list_t *self, size_t index);

list_t *list_from_array(region_t *region, const array_t *array);
