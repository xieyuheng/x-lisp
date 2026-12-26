#include "index.h"

// https://en.wikipedia.org/wiki/UTF-8

uint8_t utf8_char_length(char c) {
  uint8_t byte = c;
  uint8_t pattern_1 = 0x00; // 0b0_______ >> 7
  uint8_t pattern_2 = 0x06; // 0b110_____ >> 5
  uint8_t pattern_3 = 0x0E; // 0b1110____ >> 4
  uint8_t pattern_4 = 0x1E; // 0b11110___ >> 3

  if (byte >> 7 == pattern_1) return 1;
  if (byte >> 5 == pattern_2) return 2;
  if (byte >> 4 == pattern_3) return 3;
  if (byte >> 3 == pattern_4) return 4;

  fprintf(stderr, "utf8_char_length: invalid utf8: 0x%x\n", byte);
  exit(1);
}

code_point_t utf8_decode(const char *string) {
  assert(string);

  uint8_t mask_2 = 0x1F; // 0b00011111
  uint8_t mask_3 = 0x0F; // 0b00001111
  uint8_t mask_4 = 0x07; // 0b00000111
  uint8_t mask_r = 0x3F; // 0b00111111

  uint8_t byte_length = utf8_char_length(string[0]);
  switch (byte_length) {
  case 1: {
    return (uint8_t) string[0];
  }
  case 2: {
    uint8_t byte_1 = string[0];
    uint8_t byte_2 = string[1];
    return
      (((code_point_t) (mask_2 & byte_1)) << 6) +
      (((code_point_t) (mask_r & byte_2)) << 0);
  }
  case 3: {
    uint8_t byte_1 = string[0];
    uint8_t byte_2 = string[1];
    uint8_t byte_3 = string[2];
    return
      (((code_point_t) (mask_3 & byte_1)) << 12) +
      (((code_point_t) (mask_r & byte_2)) << 6) +
      (((code_point_t) (mask_r & byte_3)) << 0);
  }
  case 4: {
    uint8_t byte_1 = string[0];
    uint8_t byte_2 = string[1];
    uint8_t byte_3 = string[2];
    uint8_t byte_4 = string[3];
    return
      (((code_point_t) (mask_4 & byte_1)) << 18) +
      (((code_point_t) (mask_r & byte_2)) << 12) +
      (((code_point_t) (mask_r & byte_3)) << 6) +
      (((code_point_t) (mask_r & byte_4)) << 0);
  }
  }

  fprintf(stderr, "utf8_decode: invalid byte length: %u\n", byte_length);
  exit(1);
}

size_t utf8_string_length(const char *string) {
  assert(string);

  size_t length = 0;
  utf8_iter_t iter;
  utf8_iter_init(&iter, string);
  code_point_t code_point = utf8_iter_first(&iter);
  while (code_point) {
    length++;
    code_point = utf8_iter_next(&iter);
  }

  return length;
}

typedef struct {
  code_point_t start;
  code_point_t end;
} code_point_range_t;

// Code points that occupy two columns in a terminal:
// East Asian Width "W" (Wide) / "F" (Fullwidth),
// and code points with emoji presentation.
// Reference: https://www.unicode.org/Public/UNIDATA/EastAsianWidth.txt
static const code_point_range_t wide_ranges[] = {
  {0x1100, 0x115f},
  {0x2329, 0x232a},
  {0x2e80, 0x303e},
  {0x3040, 0x3247},
  {0x3250, 0x4dbf},
  {0x4e00, 0xa4c6},
  {0xa960, 0xa97c},
  {0xac00, 0xd7a3},
  {0xf900, 0xfaff},
  {0xfe10, 0xfe19},
  {0xfe30, 0xfe6b},
  {0xff01, 0xff60},
  {0xffe0, 0xffe6},
  {0x1b000, 0x1b001},
  {0x1f200, 0x1f251},
  {0x1f300, 0x1f64f},
  {0x1f680, 0x1f6ff},
  {0x1f900, 0x1f9ff},
  {0x1fa70, 0x1faff},
  {0x20000, 0x3fffd},
};

size_t code_point_display_width(code_point_t code_point) {
  size_t count = sizeof(wide_ranges) / sizeof(wide_ranges[0]);
  for (size_t i = 0; i < count; i++) {
    code_point_range_t range = wide_ranges[i];
    if (range.start <= code_point && code_point <= range.end) {
      return 2;
    }
  }

  return 1;
}

void utf8_encode_into(code_point_t code_point, char *dest) {
  assert(dest);

  uint8_t pattern_r = 0x80;
  uint8_t pattern_2 = 0xC0;
  uint8_t pattern_3 = 0xE0;
  uint8_t pattern_4 = 0xF0;

  if (code_point <= 0x007F) {
    dest[0] = (char) code_point;
    return;
  }

  if (code_point <= 0x07FF) {
    dest[0] = (char) (pattern_2 | (code_point >> 6));
    dest[1] = (char) (pattern_r | (code_point & 0x3F));
    return;
  }

  if (code_point <= 0xFFFF) {
    dest[0] = (char) (pattern_3 | (code_point >> 12));
    dest[1] = (char) (pattern_r | ((code_point >> 6) & 0x3F));
    dest[2] = (char) (pattern_r | (code_point & 0x3F));
    return;
  }

  if (code_point <= 0x10FFFF) {
    dest[0] = (char) (pattern_4 | (code_point >> 18));
    dest[1] = (char) (pattern_r | ((code_point >> 12) & 0x3F));
    dest[2] = (char) (pattern_r | ((code_point >> 6) & 0x3F));
    dest[3] = (char) (pattern_r | (code_point & 0x3F));
    return;
  }

  fprintf(stderr, "utf8_encode_into: code point too large: 0x%x\n", code_point);
  exit(1);
}

char *utf8_encode(region_t *region, code_point_t code_point) {
  assert(region);

  char *dest = region_alloc(region, 5);
  utf8_encode_into(code_point, dest);
  size_t length = utf8_char_length(dest[0]);
  dest[length] = '\0';
  return dest;
}
