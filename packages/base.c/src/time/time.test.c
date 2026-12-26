#include "index.h"

int main(void) {
  uint64_t t1 = time_nanosecond();
  uint64_t t2 = time_nanosecond();
  assert(t2 >= t1);
  assert(time_nanosecond_sleep(0));
  assert(!time_nanosecond_sleep(-1));
  assert(time_second() >= 0);
  assert(time_millisecond() >= 0);
  return 0;
}
