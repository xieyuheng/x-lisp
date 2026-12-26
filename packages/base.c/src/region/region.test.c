#include "index.h"

int main(void) {
  region_t *region = make_region();

  uint8_t *first = region_alloc(region, 1);
  assert(first);
  assert(((uintptr_t) first % _Alignof(max_align_t)) == 0);
  first[0] = 42;

  uint8_t *second = region_alloc(region, 17);
  assert(second);
  assert(second != first);
  assert(((uintptr_t) second % _Alignof(max_align_t)) == 0);

  region_clear(region);
  uint8_t *reused = region_alloc(region, 1);
  assert(reused == first);

  size_t chunk_size = 64 * 1024;
  uint8_t *big = region_alloc(region, chunk_size);
  assert(big);
  assert(((uintptr_t) big % _Alignof(max_align_t)) == 0);
  big[0] = 1;
  big[chunk_size - 1] = 2;
  assert(big[0] == 1);
  assert(big[chunk_size - 1] == 2);

  region_clear(region);

  uint8_t *p1 = region_alloc(region, 40000);
  uint8_t *p2 = region_alloc(region, 40000);
  uint8_t *p3 = region_alloc(region, 40000);
  assert(p1);
  assert(p2);
  assert(p3);
  assert(((uintptr_t) p1 % _Alignof(max_align_t)) == 0);
  assert(((uintptr_t) p2 % _Alignof(max_align_t)) == 0);
  assert(((uintptr_t) p3 % _Alignof(max_align_t)) == 0);
  assert(p1 != p2);
  assert(p2 != p3);

  p1[0] = 1;
  p2[0] = 2;
  p3[0] = 3;
  assert(p1[0] == 1);
  assert(p2[0] == 2);
  assert(p3[0] == 3);

  region_clear(region);

  uint8_t *a1 = region_alloc_aligned(region, 1, 64);
  assert(a1);
  assert(((uintptr_t) a1 % 64) == 0);

  uint8_t *a2 = region_alloc_aligned(region, 33, 4096);
  assert(a2);
  assert(((uintptr_t) a2 % 4096) == 0);

  uint8_t *a3 = region_alloc_aligned(region, 7, 1);
  assert(a3);
  assert(((uintptr_t) a3 % _Alignof(max_align_t)) == 0);

  uint8_t *a4 = region_alloc(region, 13);
  assert(a4);
  assert(((uintptr_t) a4 % _Alignof(max_align_t)) == 0);

  uint8_t *large = region_alloc(region, 60000);
  assert(large);

  uint8_t *a5 = region_alloc_aligned(region, 8000, 4096);
  assert(a5);
  assert(((uintptr_t) a5 % 4096) == 0);
  a5[0] = 1;
  a5[7999] = 2;
  assert(a5[0] == 1);
  assert(a5[7999] == 2);

  uint8_t *a6 = region_alloc_aligned(region, 70000, 4096);
  assert(a6);
  assert(((uintptr_t) a6 % 4096) == 0);
  a6[0] = 3;
  a6[69999] = 4;
  assert(a6[0] == 3);
  assert(a6[69999] == 4);

  region_clear(region);
  uint8_t *dirty = region_alloc(region, 1024);
  memset(dirty, 0xff, 1024);
  region_clear(region);

  uint8_t *zeroed = region_alloc_zeroed(region, 1024);
  assert(zeroed == dirty);
  for (size_t i = 0; i < 1024; i++) {
    assert(zeroed[i] == 0);
  }

  region_clear(region);
  uint8_t *dirty_aligned = region_alloc(region, 64080);
  memset(dirty_aligned, 0xff, 64080);
  region_clear(region);

  uint8_t *zeroed_aligned = region_alloc_zeroed_aligned(region, 60000, 4096);
  assert(((uintptr_t) zeroed_aligned % 4096) == 0);
  for (size_t i = 0; i < 60000; i++) {
    assert(zeroed_aligned[i] == 0);
  }

  region_clear(region);
  region_mark_t start = region_mark(region);
  uint8_t *m1 = region_alloc(region, 128);
  region_rewind(region, start);
  uint8_t *m1_again = region_alloc(region, 128);
  assert(m1_again == m1);

  region_clear(region);
  uint8_t *base = region_alloc(region, 100);
  assert(base);
  region_mark_t mark1 = region_mark(region);
  uint8_t *after1 = region_alloc(region, 100);
  region_mark_t mark2 = region_mark(region);
  uint8_t *after2 = region_alloc(region, 100);
  assert(after1 != after2);

  region_rewind(region, mark2);
  uint8_t *after2_again = region_alloc(region, 100);
  assert(after2_again == after2);

  region_rewind(region, mark1);
  uint8_t *after1_again = region_alloc(region, 100);
  assert(after1_again == after1);

  region_clear(region);
  region_mark_t before_chunks = region_mark(region);
  uint8_t *c1 = region_alloc(region, 40000);
  uint8_t *c2 = region_alloc(region, 40000);
  assert(c1);
  assert(c2);
  assert(c1 != c2);

  region_rewind(region, before_chunks);
  uint8_t *c1_again = region_alloc(region, 40000);
  assert(c1_again == c1);

  {
    region_t *scratch = use_scratch_region();
    assert(scratch);
    assert(use_scratch_region() == scratch);

    region_mark_t mark = region_mark(scratch);
    uint8_t *p = region_alloc(scratch, 128);
    p[0] = 1;
    region_rewind(scratch, mark);
    uint8_t *p_again = region_alloc(scratch, 128);
    assert(p_again == p);
    region_rewind(scratch, mark);
  }

  region_free(region);
  return 0;
}
