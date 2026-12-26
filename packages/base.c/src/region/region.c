#include "index.h"

#define REGION_CHUNK_CAPACITY ((size_t) 64 * 1024)

typedef struct region_chunk_t {
  struct region_chunk_t *next;
  size_t capacity;
  size_t used;
  uint8_t *data;
} region_chunk_t;

struct region_t {
  region_chunk_t *first_chunk;
  region_chunk_t *current_chunk;
};

static region_chunk_t *make_chunk(size_t capacity) {
  assert(capacity > 0);

  region_chunk_t *self = malloc(sizeof(region_chunk_t));
  assert(self);

  uint8_t *data = malloc(capacity);
  assert(data);

  self->next = NULL;
  self->data = data;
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
    free(chunk->data);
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

static size_t align_padding(uintptr_t address, size_t alignment) {
  size_t misalign = (size_t) (address % alignment);
  return misalign == 0 ? 0 : alignment - misalign;
}

void *region_alloc_aligned(region_t *self, size_t size, size_t alignment) {
  assert(self);
  assert(size > 0);
  assert(alignment > 0);
  assert((alignment & (alignment - 1)) == 0); // power of two

  // malloc guarantees alignment suitable for any fundamental C type, i.e. max_align_t.
  // Never return memory less aligned than malloc would.
  size_t min_alignment = _Alignof(max_align_t);
  if (alignment < min_alignment) alignment = min_alignment;

  region_chunk_t *chunk = self->current_chunk;
  assert(chunk);

  size_t padding = align_padding((uintptr_t) chunk->data + chunk->used, alignment);

  if (size + padding > chunk->capacity - chunk->used) {
    size_t capacity = size + alignment - 1;
    if (capacity < REGION_CHUNK_CAPACITY) {
      capacity = REGION_CHUNK_CAPACITY;
    }

    chunk = make_chunk(capacity);
    append_chunk(self, chunk);
    padding = align_padding((uintptr_t) chunk->data, alignment);
  }

  void *pointer = chunk->data + chunk->used + padding;
  assert(((uintptr_t) pointer % alignment) == 0);
  chunk->used += padding + size;
  return pointer;
}

void *region_alloc_zeroed_aligned(region_t *self, size_t size, size_t alignment) {
  void *pointer = region_alloc_aligned(self, size, alignment);
  memset(pointer, 0, size);
  return pointer;
}

void *region_alloc(region_t *self, size_t size) {
  // malloc guarantees alignment suitable for any fundamental C type, i.e. max_align_t.
  // Delegate to region_alloc_aligned to match malloc's alignment guarantee.
  return region_alloc_aligned(self, size, _Alignof(max_align_t));
}

void *region_alloc_zeroed(region_t *self, size_t size) {
  // malloc guarantees alignment suitable for any fundamental C type, i.e. max_align_t.
  // Delegate to region_alloc_zeroed_aligned to match malloc's alignment guarantee.
  return region_alloc_zeroed_aligned(self, size, _Alignof(max_align_t));
}

region_mark_t region_mark(const region_t *self) {
  assert(self);
  assert(self->current_chunk);

  return (region_mark_t) {
    .region = self,
    .chunk = self->current_chunk,
    .offset = self->current_chunk->used,
  };
}

static bool region_has_chunk(
  const region_t *self,
  const region_chunk_t *chunk
) {
  for (const region_chunk_t *cursor = self->first_chunk;
       cursor;
       cursor = cursor->next) {
    if (cursor == chunk) return true;
  }
  return false;
}

void region_rewind(region_t *self, region_mark_t mark) {
  assert(self);
  assert(mark.region == self);
  assert(mark.chunk);

  region_chunk_t *chunk = (region_chunk_t *) mark.chunk;
  assert(region_has_chunk(self, chunk));
  assert(mark.offset <= chunk->used);

  free_chunks(chunk->next);
  chunk->next = NULL;
  chunk->used = mark.offset;
  self->current_chunk = chunk;
}
