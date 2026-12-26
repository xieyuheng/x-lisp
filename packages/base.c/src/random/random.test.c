#include "index.h"

int main(void) {
  for (size_t i = 0; i < 100; i++) {
    int64_t n = random_int(0, 10);
    assert(n >= 0 && n < 10);

    double f = random_float(0, 10);
    assert(f >= 0 && f < 10);
  }

  return 0;
}
