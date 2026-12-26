#pragma once

// A list iterator holds pointers into the list's internal nodes.
// Any mutation of the list invalidates existing iterators.
struct list_iter_t {
  const list_t *list;
  const list_node_t *node;
};

void list_iter_init(list_iter_t *self, const list_t *list);
void *list_iter_next(list_iter_t *self);
