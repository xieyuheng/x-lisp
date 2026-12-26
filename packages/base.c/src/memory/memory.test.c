#include "index.h"
#include <assert.h>

int main(void) {
  {
    uint8_t bytes[4] = {1, 2, 3, 4};
    memory_clear(bytes, sizeof bytes);
    for (size_t i = 0; i < sizeof bytes; i++) {
      assert(bytes[i] == 0);
    }
  }

  {
    uint8_t source[4] = {1, 2, 3, 4};
    uint8_t dest[4] = {0, 0, 0, 0};
    memory_copy(dest, source, sizeof dest);
    for (size_t i = 0; i < sizeof dest; i++) {
      assert(dest[i] == source[i]);
    }
  }

  {
    uint16_t x = 0x0001;
    uint16_t y = 0;
    memory_copy(&y, &x, sizeof(uint16_t));
    assert(y == 0x0001);
    memory_copy_reverse(&y, &x, sizeof(uint16_t));
    assert(y == 0x0100);
  }

  {
    uint16_t x = 0x1234;
    uint16_t y = 0;
    uint16_t z = 0;
    memory_store(&y, x);
    assert(y == x);
    memory_load(&y, z);
    assert(z == x);
  }

  {
    uint16_t one = 0x0001;
    uint8_t first_byte = *((uint8_t *) &one);
    assert(memory_is_little_endian() == (first_byte == 0x01));
  }

  return 0;
}
