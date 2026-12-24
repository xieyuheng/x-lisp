#include "index.h"

#define REGION_CHUNK_CAPACITY ((size_t) 64 * 1024)

typedef struct region_chunk_t {
  struct region_chunk_t *next;
  size_t capacity;
  size_t used;
  // malloc guarantees alignment suitable for any fundamental C type, i.e. max_align_t.
  // Align data to max_align_t so chunk payloads have the same guarantee as malloc.
  _Alignas(max_align_t) uint8_t data[];
} region_chunk_t;

struct region_t {
  region_chunk_t *first_chunk;
  region_chunk_t *current_chunk;
};

static region_chunk_t *make_chunk(size_t capacity) {
  assert(capacity > 0);

  region_chunk_t *self = malloc(offsetof(region_chunk_t, data) + capacity);
  assert(self);

  self->next = NULL;
  self->capacity = capacity;
  self->used = 0;
  return self;
}

static void append_chunk(region_t *self, region_chunk_t *chunk) {
  assert(self);
  assert(chunk);
  assert(self->current_chunk);

  self->current_chunk->next = chunk;
  self->current_chunk = chunk;
}

static void free_chunks(region_chunk_t *chunk) {
  while (chunk) {
    region_chunk_t *next = chunk->next;
    free(chunk);
    chunk = next;
  }
}

region_t *make_region(void) {
  region_t *self = malloc(sizeof(region_t));
  assert(self);

  region_chunk_t *chunk = make_chunk(REGION_CHUNK_CAPACITY);
  self->first_chunk = chunk;
  self->current_chunk = chunk;
  return self;
}

void region_free(region_t *self) {
  assert(self);
  free_chunks(self->first_chunk);
  free(self);
}

void region_clear(region_t *self) {
  assert(self);
  assert(self->first_chunk);

  free_chunks(self->first_chunk->next);
  self->first_chunk->next = NULL;
  self->first_chunk->used = 0;
  self->current_chunk = self->first_chunk;
}

static size_t align_up_size(size_t size, size_t alignment) {
  size_t remainder = size % alignment;
  if (remainder == 0) return size;
  return size + (alignment - remainder);
}

void *region_alloc(region_t *self, size_t size) {
  assert(self);
  assert(size > 0);

  // malloc guarantees alignment suitable for any fundamental C type, i.e. max_align_t.
  // Align each allocation to max_align_t to match malloc's alignment guarantee.
  size_t alignment = _Alignof(max_align_t);
  size_t aligned_size = align_up_size(size, alignment);
  region_chunk_t *chunk = self->current_chunk;
  assert(chunk);
  assert(chunk->used % alignment == 0);

  if (aligned_size > chunk->capacity - chunk->used) {
    size_t capacity = aligned_size > REGION_CHUNK_CAPACITY
      ? aligned_size
      : REGION_CHUNK_CAPACITY;
    chunk = make_chunk(capacity);
    append_chunk(self, chunk);
  }

  void *pointer = chunk->data + chunk->used;
  assert(((uintptr_t) pointer % alignment) == 0);
  chunk->used += aligned_size;
  return pointer;
}
