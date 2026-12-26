#pragma once

region_t *make_region(void);
void region_free(region_t *self);
void region_clear(region_t *self);

// Allocate uninitialized memory aligned to max_align_t.
void *region_alloc(region_t *self, size_t size);

// Allocate zeroed memory aligned to max_align_t.
void *region_alloc_zeroed(region_t *self, size_t size);

// `alignment` must be a non-zero power of two.
// The returned pointer is aligned to at least max(alignment, _Alignof(max_align_t)).
void *region_alloc_aligned(region_t *self, size_t size, size_t alignment);
void *region_alloc_zeroed_aligned(region_t *self, size_t size, size_t alignment);

struct region_mark_t {
  void *chunk;
  size_t offset;
};

// Thread-local reusable scratch region; use with region_mark/region_rewind.
extern _Thread_local region_t *scratch_region;

region_mark_t region_mark(const region_t *self);
void region_rewind(region_t *self, region_mark_t mark);
