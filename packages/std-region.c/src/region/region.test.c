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

  region_free(region);
  return 0;
}
