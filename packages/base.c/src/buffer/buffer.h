#pragma once

// Allocate a buffer with uninitialized bytes.
// Bytes skipped by buffer_put_byte are also uninitialized.
buffer_t *make_buffer(region_t *region);

// Allocate a zero-initialized buffer that stays zero-initialized when it grows.
buffer_t *make_zero_buffer(region_t *region, size_t length);

// Return the region that owns this buffer.
region_t *buffer_region(const buffer_t *self);

size_t buffer_capacity(const buffer_t *self);
size_t buffer_length(const buffer_t *self);
void buffer_seek(buffer_t *self, size_t cursor);
void buffer_clear(buffer_t *self);

// Return the current internal byte storage.
// The returned pointer may be invalidated by subsequent buffer mutations,
// for example when the buffer grows.
uint8_t *buffer_raw_bytes(const buffer_t *self);

buffer_t *buffer_copy(region_t *region, const buffer_t *self);
bool buffer_equal(const buffer_t *left, const buffer_t *right);

void buffer_ensure_capacity(buffer_t *self, size_t capacity);

uint8_t buffer_get_byte(const buffer_t *self, size_t index);
void buffer_put_byte(buffer_t *self, size_t index, uint8_t byte);
void buffer_put_bytes(buffer_t *self, size_t index, const uint8_t *bytes, size_t count);

void buffer_append_byte(buffer_t *self, uint8_t byte);
void buffer_append_bytes(buffer_t *self, const uint8_t *bytes, size_t count);
void buffer_append_char(buffer_t *self, char c);
void buffer_append_string(buffer_t *self, const char *string);
void buffer_append_substring(buffer_t *self, const char *string, size_t start, size_t end);

char *buffer_to_string(region_t *region, const buffer_t *self);
