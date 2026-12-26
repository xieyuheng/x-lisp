#include "index.h"

int64_t int_max(int64_t x, int64_t y) {
  if (x > y) return x;
  return y;
}

int64_t int_min(int64_t x, int64_t y) {
  if (x < y) return x;
  return y;
}

uint64_t uint_max(uint64_t x, uint64_t y) {
  if (x > y) return x;
  return y;
}

uint64_t uint_min(uint64_t x, uint64_t y) {
  if (x < y) return x;
  return y;
}

char *uint_to_string(region_t *region, uint64_t self) {
  assert(region);

  char buffer[32];
  int length = snprintf(buffer, sizeof buffer, "%" PRIu64, self);
  assert(length >= 0);
  assert((size_t) length < sizeof buffer);

  char *result = region_alloc(region, (size_t) length + 1);
  memcpy(result, buffer, (size_t) length + 1);
  return result;
}

// ₀₁₂₃₄₅₆₇₈₉₊₋₌₍₎
static const char *subscript_digits[10] = {
  "₀", "₁", "₂", "₃", "₄", "₅", "₆", "₇", "₈", "₉",
};

// ⁰¹²³⁴⁵⁶⁷⁸⁹⁺⁻⁼⁽⁾
static const char *superscript_digits[10] = {
  "⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹",
};

static char *uint_to_unicode_digits(
  region_t *region,
  uint64_t self,
  const char *const *digits
) {
  assert(region);

  char buffer[32];
  int length = snprintf(buffer, sizeof buffer, "%" PRIu64, self);
  assert(length >= 0);
  assert((size_t) length < sizeof buffer);

  char *result = region_alloc(region, (size_t) length * 4 + 1);
  size_t cursor = 0;
  for (int i = 0; i < length; i++) {
    const char *part = digits[buffer[i] - '0'];
    size_t part_length = strlen(part);
    memcpy(result + cursor, part, part_length);
    cursor += part_length;
  }

  result[cursor] = '\0';
  return result;
}

char *uint_to_subscript(region_t *region, uint64_t self) {
  return uint_to_unicode_digits(region, self, subscript_digits);
}

char *uint_to_superscript(region_t *region, uint64_t self) {
  return uint_to_unicode_digits(region, self, superscript_digits);
}

size_t uint_decimal_length(uint64_t self) {
  if (self == 0) return 1;

  size_t length = 0;
  while (self > 0) {
    length++;
    self /= 10;
  }

  return length;
}

uint64_t int_relu(int64_t self) {
  return self > 0 ? (uint64_t) self : 0;
}

void print_int(int64_t self) {
  printf("%" PRId64, self);
}

void print_uint(uint64_t self) {
  printf("%" PRIu64, self);
}

uint64_t uint_align(uint64_t alignment, uint64_t n) {
  uint64_t remainder = n % alignment;
  if (remainder == 0) return n;
  return n + alignment - remainder;
}

uint64_t uint_align_to_power_of_two(uint64_t n) {
  if (n == 0) return 0;

  uint64_t aligned = 1;
  while (aligned < n) {
    aligned = aligned << 1;
  }

  return aligned;
}
