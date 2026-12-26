#include "index.h"

int main(void) {
  region_t *region = make_region();

  assert(uint_max(1, 2) == 2);
  assert(uint_min(1, 2) == 1);

  assert(string_equal(uint_to_string(region, 123), "123"));
  assert(string_equal(uint_to_subscript(region, 123), "₁₂₃"));
  assert(string_equal(uint_to_superscript(region, 123), "¹²³"));

  assert(uint_decimal_length(1) == 1);
  assert(uint_decimal_length(12) == 2);
  assert(uint_decimal_length(123) == 3);
  assert(uint_decimal_length(1234) == 4);

  assert(int_relu(1) == 1);
  assert(int_relu(-1) == 0);

  assert(uint_align(16, 0) == 0);
  assert(uint_align(16, 8) == 16);
  assert(uint_align(16, 16) == 16);
  assert(uint_align(16, 24) == 32);

  assert(uint_align_to_power_of_two(0) == 0);
  assert(uint_align_to_power_of_two(1) == 1);
  assert(uint_align_to_power_of_two(2) == 2);
  assert(uint_align_to_power_of_two(3) == 4);
  assert(uint_align_to_power_of_two(4) == 4);
  assert(uint_align_to_power_of_two(5) == 8);
  assert(uint_align_to_power_of_two(8) == 8);
  assert(uint_align_to_power_of_two(16) == 16);
  assert(uint_align_to_power_of_two(24) == 32);

  region_free(region);
  return 0;
}
