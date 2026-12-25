#include "index.h"

struct list_t {
  region_t *region;
  list_node_t *first_node;
  list_node_t *last_node;
  list_node_t *free_node;
  size_t length;
  equal_fn_t *equal_fn;
};

static list_node_t *list_node_acquire(list_t *self, void *value) {
  list_node_t *node = self->free_node;

  if (node) {
    self->free_node = node->next;
  } else {
    node = region_alloc(self->region, sizeof(list_node_t));
  }

  node->prev = NULL;
  node->next = NULL;
  node->value = value;
  return node;
}

static void list_node_release(list_t *self, list_node_t *node) {
  assert(self);
  assert(node);

  node->prev = NULL;
  node->next = self->free_node;
  node->value = NULL;
  self->free_node = node;
}

static void list_unlink(list_t *self, list_node_t *node) {
  assert(self);
  assert(node);

  if (node->prev) {
    node->prev->next = node->next;
  } else {
    self->first_node = node->next;
  }

  if (node->next) {
    node->next->prev = node->prev;
  } else {
    self->last_node = node->prev;
  }

  self->length--;
}

list_t *make_list(region_t *region) {
  assert(region);

  list_t *self = region_alloc(region, sizeof(list_t));
  self->region = region;
  self->first_node = NULL;
  self->last_node = NULL;
  self->free_node = NULL;
  self->length = 0;
  self->equal_fn = NULL;
  return self;
}

region_t *list_region(const list_t *self) {
  assert(self);
  return self->region;
}

void list_clear(list_t *self) {
  assert(self);

  list_node_t *node = self->first_node;
  while (node) {
    list_node_t *next = node->next;
    list_node_release(self, node);
    node = next;
  }

  self->first_node = NULL;
  self->last_node = NULL;
  self->length = 0;
}

void list_put_equal_fn(list_t *self, equal_fn_t *equal_fn) {
  assert(self);
  self->equal_fn = equal_fn;
}

list_t *list_copy(region_t *region, const list_t *self) {
  assert(region);
  assert(self);

  list_t *list = make_list(region);
  list->equal_fn = self->equal_fn;

  list_node_t *node = self->first_node;
  while (node) {
    list_push(list, node->value);
    node = node->next;
  }

  return list;
}

list_t *list_copy_reversed(region_t *region, const list_t *self) {
  assert(region);
  assert(self);

  list_t *list = make_list(region);
  list->equal_fn = self->equal_fn;

  list_node_t *node = self->first_node;
  while (node) {
    list_push_front(list, node->value);
    node = node->next;
  }

  return list;
}

size_t list_length(const list_t *self) {
  assert(self);
  return self->length;
}

bool list_is_empty(const list_t *self) {
  assert(self);
  return self->length == 0;
}

bool list_member(const list_t *self, const void *value) {
  assert(self);

  list_node_t *node = self->first_node;
  while (node) {
    if ((node->value == value) ||
        (self->equal_fn && self->equal_fn(node->value, value))) {
      return true;
    }
    node = node->next;
  }

  return false;
}

bool list_remove(list_t *self, const void *value) {
  assert(self);

  list_node_t *node = self->first_node;
  while (node) {
    if ((node->value == value) ||
        (self->equal_fn && self->equal_fn(node->value, value))) {
      break;
    }
    node = node->next;
  }

  if (!node) return false;

  list_unlink(self, node);
  list_node_release(self, node);
  return true;
}

void *list_find(list_t *self, const void *value) {
  assert(self);

  list_node_t *node = self->first_node;
  while (node) {
    if ((node->value == value) ||
        (self->equal_fn && self->equal_fn(node->value, value))) {
      return node->value;
    }
    node = node->next;
  }

  return NULL;
}

const list_node_t *list_first_node(const list_t *self) {
  assert(self);
  return self->first_node;
}

const list_node_t *list_last_node(const list_t *self) {
  assert(self);
  return self->last_node;
}

void *list_first(const list_t *self) {
  assert(self);
  if (self->first_node) {
    return self->first_node->value;
  }
  return NULL;
}

void *list_last(const list_t *self) {
  assert(self);
  if (self->last_node) {
    return self->last_node->value;
  }
  return NULL;
}

void list_push(list_t *self, void *value) {
  assert(self);

  list_node_t *node = list_node_acquire(self, value);
  if (self->last_node) {
    self->last_node->next = node;
    node->prev = self->last_node;
  } else {
    self->first_node = node;
  }

  self->last_node = node;
  self->length++;
}

void *list_pop(list_t *self) {
  assert(self);
  list_node_t *node = self->last_node;
  if (!node) return NULL;

  void *value = node->value;
  list_unlink(self, node);
  list_node_release(self, node);
  return value;
}

void list_push_front(list_t *self, void *value) {
  assert(self);

  list_node_t *node = list_node_acquire(self, value);
  if (self->first_node) {
    self->first_node->prev = node;
    node->next = self->first_node;
  } else {
    self->last_node = node;
  }

  self->first_node = node;
  self->length++;
}

void *list_pop_front(list_t *self) {
  assert(self);
  list_node_t *node = self->first_node;
  if (!node) return NULL;

  void *value = node->value;
  list_unlink(self, node);
  list_node_release(self, node);
  return value;
}

void *list_get(const list_t *self, size_t index) {
  assert(self);

  list_node_t *node = self->first_node;
  while (node) {
    if (index == 0) return node->value;
    node = node->next;
    index--;
  }

  return NULL;
}

list_t *list_from_array(region_t *region, const array_t *array) {
  assert(region);
  assert(array);

  list_t *list = make_list(region);
  for (size_t i = 0; i < array_length(array); i++) {
    list_push(list, array_get(array, i));
  }

  return list;
}
