#pragma once

region_t *make_region(void);
void region_free(region_t *self);
void region_clear(region_t *self);

// Alignment guaranteed by `malloc`, and therefore by region allocations.
// UCRT's <stddef.h> does not define max_align_t in C mode, so MSVC uses
// the documented malloc alignment (2 * sizeof(void *)) instead.
#if defined(_MSC_VER)
#define REGION_MALLOC_ALIGNMENT ((size_t) (2 * sizeof(void *)))
#else
#define REGION_MALLOC_ALIGNMENT ((size_t) _Alignof(max_align_t))
#endif

// Allocate uninitialized memory aligned to REGION_MALLOC_ALIGNMENT.
void *region_alloc(region_t *self, size_t size);

// Allocate zeroed memory aligned to REGION_MALLOC_ALIGNMENT.
void *region_alloc_zeroed(region_t *self, size_t size);

// `alignment` must be a non-zero power of two.
// The returned pointer is aligned to at least
// max(alignment, REGION_MALLOC_ALIGNMENT).
void *region_alloc_aligned(region_t *self, size_t size, size_t alignment);
void *region_alloc_zeroed_aligned(region_t *self, size_t size, size_t alignment);

// A mark records a position in `region`.
//
// A mark belongs to exactly one region and is only valid for that region.
// It stays valid across repeated rewinds to the same mark, but becomes
// invalid if `region_clear` is called or a rewind moves before it.
// Marks must be used in LIFO order.
struct region_mark_t {
  const region_t *region;
  void *chunk;
  size_t offset;
};

region_mark_t region_mark(const region_t *self);

// Rewind `self` to `mark`, freeing all chunks allocated after it.
//
// `mark` must have been returned by `region_mark(self)` and must still be
// valid. Rewinding to the same mark multiple times is allowed.
void region_rewind(region_t *self, region_mark_t mark);
