#pragma once

typedef struct region_t region_t;

// Opaque mark returned by `region_mark`.
// Its fields are implementation details; only pass it back to `region_rewind`.
typedef struct region_mark_t {
  void *chunk;
  size_t offset;
} region_mark_t;
