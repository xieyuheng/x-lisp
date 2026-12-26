#include "index.h"

#define DEFAULT_CAPACITY ((size_t) 256)

struct buffer_t {
  region_t *region;
  size_t capacity;
  size_t cursor;
  uint8_t *bytes;
  // Whether newly grown bytes should be zeroed.
  bool zero_on_grow;
};

buffer_t *make_buffer(region_t *region) {
  assert(region);

  buffer_t *self = region_alloc(region, sizeof(buffer_t));
  self->region = region;
  self->capacity = DEFAULT_CAPACITY;
  self->cursor = 0;
  self->bytes = region_alloc(region, self->capacity);
  self->zero_on_grow = false;
  return self;
}

buffer_t *make_zero_buffer(region_t *region, size_t length) {
  assert(region);

  buffer_t *self = region_alloc(region, sizeof(buffer_t));
  self->region = region;
  self->capacity = length > 0 ? length : 1;
  self->cursor = length;
  self->bytes = region_alloc_zeroed(region, self->capacity);
  self->zero_on_grow = true;
  return self;
}

region_t *buffer_region(const buffer_t *self) {
  assert(self);
  return self->region;
}

size_t buffer_capacity(const buffer_t *self) {
  assert(self);
  return self->capacity;
}

size_t buffer_length(const buffer_t *self) {
  assert(self);
  return self->cursor;
}

void buffer_seek(buffer_t *self, size_t cursor) {
  assert(self);
  buffer_ensure_capacity(self, cursor);
  self->cursor = cursor;
}

void buffer_clear(buffer_t *self) {
  assert(self);
  self->cursor = 0;
}

uint8_t *buffer_raw_bytes(const buffer_t *self) {
  assert(self);
  return self->bytes;
}

buffer_t *buffer_copy(region_t *region, const buffer_t *self) {
  assert(region);
  assert(self);

  size_t length = buffer_length(self);
  size_t capacity = length > 0 ? length : 1;

  buffer_t *copy = region_alloc(region, sizeof(buffer_t));
  copy->region = region;
  copy->capacity = capacity;
  copy->cursor = length;
  copy->zero_on_grow = self->zero_on_grow;
  copy->bytes = self->zero_on_grow
    ? region_alloc_zeroed(region, capacity)
    : region_alloc(region, capacity);

  memcpy(copy->bytes, self->bytes, length);
  return copy;
}

bool buffer_equal(const buffer_t *left, const buffer_t *right) {
  assert(left);
  assert(right);

  if (left == right) return true;
  if (buffer_length(left) != buffer_length(right)) return false;
  return memcmp(left->bytes, right->bytes, buffer_length(left)) == 0;
}

static bool buffer_is_full_capacity(const buffer_t *self) {
  return buffer_length(self) == self->capacity;
}

static void buffer_double_capacity(buffer_t *self) {
  assert(self);

  size_t new_capacity = self->capacity * 2;
  uint8_t *bytes = self->zero_on_grow
    ? region_alloc_zeroed(self->region, new_capacity)
    : region_alloc(self->region, new_capacity);

  memcpy(bytes, self->bytes, self->cursor);
  self->bytes = bytes;
  self->capacity = new_capacity;
}

void buffer_ensure_capacity(buffer_t *self, size_t capacity) {
  assert(self);
  while (capacity > self->capacity) {
    buffer_double_capacity(self);
  }
}

uint8_t buffer_get_byte(const buffer_t *self, size_t index) {
  assert(self);
  assert(index < buffer_length(self));
  return self->bytes[index];
}

void buffer_put_byte(buffer_t *self, size_t index, uint8_t byte) {
  assert(self);
  buffer_ensure_capacity(self, index + 1);

  if (index + 1 > self->cursor) {
    self->cursor = index + 1;
  }

  self->bytes[index] = byte;
}

void buffer_put_bytes(buffer_t *self, size_t index, const uint8_t *bytes, size_t count) {
  assert(self);
  for (size_t i = 0; i < count; i++) {
    buffer_put_byte(self, index + i, bytes[i]);
  }
}

void buffer_append_byte(buffer_t *self, uint8_t byte) {
  assert(self);
  if (buffer_is_full_capacity(self)) {
    buffer_double_capacity(self);
  }

  self->bytes[self->cursor] = byte;
  self->cursor++;
}

void buffer_append_bytes(buffer_t *self, const uint8_t *bytes, size_t count) {
  assert(self);
  for (size_t i = 0; i < count; i++) {
    buffer_append_byte(self, bytes[i]);
  }
}

void buffer_append_char(buffer_t *self, char c) {
  buffer_append_byte(self, (uint8_t) c);
}

void buffer_append_string(buffer_t *self, const char *string) {
  assert(self);
  assert(string);

  size_t length = strlen(string);
  for (size_t i = 0; i < length; i++) {
    buffer_append_char(self, string[i]);
  }
}

void buffer_append_substring(buffer_t *self, const char *string, size_t start, size_t end) {
  assert(self);
  assert(string);
  assert(start <= end);

  for (size_t i = start; i < end; i++) {
    buffer_append_char(self, string[i]);
  }
}

char *buffer_to_string(region_t *region, const buffer_t *self) {
  assert(region);
  assert(self);

  size_t length = buffer_length(self);
  char *string = region_alloc(region, length + 1);
  memcpy(string, self->bytes, length);
  string[length] = '\0';
  return string;
}
