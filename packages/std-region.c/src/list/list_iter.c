#include "index.h"

void list_iter_init(list_iter_t *self, const list_t *list) {
  assert(self);
  assert(list);

  self->list = list;
  self->node = list_first_node(list);
}

void *list_iter_next(list_iter_t *self) {
  assert(self);

  if (!self->node) return NULL;

  void *value = self->node->value;
  self->node = self->node->next;
  return value;
}
