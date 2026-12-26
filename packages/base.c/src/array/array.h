#pragma once

// array implemented by growable circular buffer

array_t *make_array(region_t *region);

// Return the region that owns this array.
region_t *array_region(const array_t *self);

void array_clear(array_t *self);

size_t array_length(const array_t *self);
bool array_is_empty(const array_t *self);

void *array_top(const array_t *self);
void *array_pop(array_t *self);
void array_push(array_t *self, void *value);

void *array_pop_front(array_t *self);
void array_push_front(array_t *self, void *value);

void *array_get(const array_t *self, size_t index);
void *array_pick(const array_t *self, size_t back_index);
void array_put(array_t *self, size_t index, void *value);

void array_reverse(array_t *self);
void array_swap(array_t *array, size_t left, size_t right);
