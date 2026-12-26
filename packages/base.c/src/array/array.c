#include "index.h"

#define DEFAULT_CAPACITY ((size_t) 32)

struct array_t {
  region_t *region;
  size_t capacity;
  size_t mask;
  int64_t front;
  int64_t back;
  void **values;
};

array_t *make_array(region_t *region) {
  assert(region);

  array_t *self = region_alloc(region, sizeof(array_t));
  size_t capacity = DEFAULT_CAPACITY;

  self->region = region;
  self->capacity = capacity;
  self->mask = capacity - 1;
  self->front = 0;
  self->back = 0;
  self->values = region_alloc(region, capacity * sizeof(void *));
  return self;
}

region_t *array_region(const array_t *self) {
  assert(self);
  return self->region;
}

void array_clear(array_t *self) {
  assert(self);
  self->front = 0;
  self->back = 0;
}

size_t array_length(const array_t *self) {
  assert(self);
  return (size_t) (self->back - self->front);
}

bool array_is_empty(const array_t *self) {
  assert(self);
  return self->back == self->front;
}

static bool array_is_full_capacity(const array_t *self) {
  return array_length(self) == self->capacity;
}

static void array_double_capacity(array_t *self) {
  size_t new_capacity = self->capacity * 2;
  void **values = region_alloc(
    self->region,
    new_capacity * sizeof(void *)
  );

  size_t length = array_length(self);
  for (size_t i = 0; i < length; i++) {
    values[i] = array_get(self, i);
  }

  self->values = values;
  self->capacity = new_capacity;
  self->mask = new_capacity - 1;
  self->front = 0;
  self->back = (int64_t) length;
}

void *array_top(const array_t *self) {
  assert(!array_is_empty(self));
  return self->values[((size_t) (self->back - 1)) & self->mask];
}

void *array_pop(array_t *self) {
  assert(!array_is_empty(self));
  self->back--;
  void *value = self->values[((size_t) self->back) & self->mask];
  self->values[((size_t) self->back) & self->mask] = NULL;
  return value;
}

void array_push(array_t *self, void *value) {
  assert(self);
  if (array_is_full_capacity(self)) {
    array_double_capacity(self);
  }

  self->values[((size_t) self->back) & self->mask] = value;
  self->back++;
}

void *array_pop_front(array_t *self) {
  assert(!array_is_empty(self));
  void *value = self->values[((size_t) self->front) & self->mask];
  self->values[((size_t) self->front) & self->mask] = NULL;
  self->front++;
  return value;
}

void array_push_front(array_t *self, void *value) {
  assert(self);
  if (array_is_full_capacity(self)) {
    array_double_capacity(self);
  }

  self->front--;
  self->values[((size_t) self->front) & self->mask] = value;
}

void *array_get(const array_t *self, size_t index) {
  assert(self);
  assert(index < array_length(self));
  return self->values[((size_t) self->front + index) & self->mask];
}

void *array_pick(const array_t *self, size_t back_index) {
  assert(self);
  assert(back_index < array_length(self));
  size_t index = array_length(self) - 1 - back_index;
  return array_get(self, index);
}

void array_put(array_t *self, size_t index, void *value) {
  assert(self);
  assert(index < array_length(self));
  self->values[((size_t) self->front + index) & self->mask] = value;
}

void array_reverse(array_t *self) {
  assert(self);
  size_t length = array_length(self);
  for (size_t i = 0; i < length / 2; i++) {
    void *lhs = array_get(self, i);
    void *rhs = array_get(self, length - i - 1);
    array_put(self, i, rhs);
    array_put(self, length - i - 1, lhs);
  }
}

void array_swap(array_t *array, size_t left, size_t right) {
  if (left == right) return;
  void *left_value = array_get(array, left);
  void *right_value = array_get(array, right);
  array_put(array, left, right_value);
  array_put(array, right, left_value);
}
