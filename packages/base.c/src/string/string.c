#include "index.h"

char *string_copy(region_t *region, const char *self) {
  assert(region);
  assert(self);

  size_t length = strlen(self);
  char *string = region_alloc(region, length + 1);
  memcpy(string, self, length);
  string[length] = '\0';
  return string;
}

size_t string_length(const char *self) {
  assert(self);
  return strlen(self);
}

char *string_empty(region_t *region) {
  assert(region);

  char *string = region_alloc(region, 1);
  string[0] = '\0';
  return string;
}

bool string_equal(const char *left, const char *right) {
  assert(left);
  assert(right);

  if (left == right) return true;
  return strcmp(left, right) == 0;
}

bool string_is_empty(const char *self) {
  assert(self);
  return string_equal(self, "");
}

bool string_is_blank(const char *self) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    if (!char_is_blank(self[i])) {
      return false;
    }
  }

  return true;
}

hash_code_t string_hash_code(const char *self) {
  assert(self);

  const char *pointer = (const char *) self;
  uint32_t code = 5381; // any big prime number would do.
  while (*pointer) {
    code = (code << 5) + code + *pointer++;
  }
  return code;
}

static bool string_parse_binary_int64(const char *self, int64_t *result) {
  assert(self);
  assert(result);

  const char *cursor = self;
  int sign = 1;

  if (*cursor == '+' || *cursor == '-') {
    if (*cursor == '-') sign = -1;
    cursor++;
  }

  if (cursor[0] != '0' || (cursor[1] != 'b' && cursor[1] != 'B')) {
    return false;
  }

  cursor += 2;
  if (*cursor == '\0') return false;

  uint64_t magnitude = 0;
  while (*cursor != '\0') {
    if (*cursor < '0' || *cursor > '1') return false;
    magnitude = magnitude * 2 + (uint64_t) (*cursor - '0');
    cursor++;
  }

  *result = sign * (int64_t) magnitude;
  return true;
}

static bool string_parse_binary_uint64(const char *self, uint64_t *result) {
  assert(self);
  assert(result);

  int64_t value = 0;
  if (!string_parse_binary_int64(self, &value)) return false;
  *result = (uint64_t) value;
  return true;
}

bool string_is_int_with_base(const char *self, size_t base) {
  assert(self);

  if (base == 2) {
    int64_t result = 0;
    if (string_parse_binary_int64(self, &result)) return true;
  }

  char *end = NULL;
  strtol(self, &end, (int) base);
  if (end == self) return false;
  return *end == '\0';
}

bool string_is_int(const char *self) {
  assert(self);

  int64_t result = 0;
  if (string_parse_binary_int64(self, &result)) return true;

  char *end = NULL;
  strtol(self, &end, 0);
  if (end == self) return false;
  return *end == '\0';
}

int64_t string_parse_int_with_base(const char *self, size_t base) {
  assert(self);

  if (base == 2) {
    int64_t result = 0;
    if (string_parse_binary_int64(self, &result)) return result;
  }

  char *end = NULL;
  return strtol(self, &end, (int) base);
}

uint64_t string_parse_uint_with_base(const char *self, size_t base) {
  assert(self);

  if (base == 2) {
    uint64_t result = 0;
    if (string_parse_binary_uint64(self, &result)) return result;
  }

  char *end = NULL;
  return strtoul(self, &end, (int) base);
}

int64_t string_parse_int(const char *self) {
  assert(self);

  int64_t result = 0;
  if (string_parse_binary_int64(self, &result)) return result;

  char *end = NULL;
  return strtol(self, &end, 0);
}

uint64_t string_parse_uint(const char *self) {
  assert(self);

  uint64_t result = 0;
  if (string_parse_binary_uint64(self, &result)) return result;

  char *end = NULL;
  return strtoul(self, &end, 0);
}

bool string_is_double(const char *self) {
  assert(self);

  char *end = NULL;
  strtod(self, &end);
  if (end == self) return false;
  return *end == '\0';
}

double string_parse_double(const char *self) {
  assert(self);

  char *end = NULL;
  return strtod(self, &end);
}

bool string_starts_with(const char *self, const char *prefix) {
  assert(self);
  assert(prefix);

  size_t target_length = strlen(self);
  size_t prefix_length = strlen(prefix);

  if (target_length < prefix_length) return false;

  return strncmp(self, prefix, prefix_length) == 0;
}

bool string_ends_with(const char *self, const char *postfix) {
  assert(self);
  assert(postfix);

  size_t target_length = strlen(self);
  size_t postfix_length = strlen(postfix);

  if (target_length < postfix_length) return false;

  return strncmp(
    self + (target_length - postfix_length),
    postfix,
    postfix_length
  ) == 0;
}

char *string_append(region_t *region, const char *left, const char *right) {
  assert(region);
  assert(left);
  assert(right);

  size_t left_length = strlen(left);
  size_t right_length = strlen(right);
  char *result = region_alloc(region, left_length + right_length + 1);
  memcpy(result, left, left_length);
  memcpy(result + left_length, right, right_length);
  result[left_length + right_length] = '\0';
  return result;
}

char *string_substring(region_t *region, const char *self, size_t start, size_t end) {
  assert(region);
  assert(self);
  assert(end >= start);
  assert(end <= string_length(self));

  size_t length = end - start;
  char *result = region_alloc(region, length + 1);
  memcpy(result, self + start, length);
  result[length] = '\0';
  return result;
}

int string_find_char_index(const char *self, char ch) {
  assert(self);

  char *pointer = strchr(self, ch);
  if (!pointer) return -1;
  return (int) (pointer - self);
}

int string_find_last_char_index(const char *self, char ch) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    size_t last_index = string_length(self) - 1 - i;
    if (self[last_index] == ch) {
      return (int) last_index;
    }
  }

  return -1;
}

int string_find_blank_index(const char *self) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    if (char_is_blank(self[i])) {
      return (int) i;
    }
  }

  return -1;
}

int string_find_last_blank_index(const char *self) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    size_t last_index = string_length(self) - 1 - i;
    if (char_is_blank(self[last_index])) {
      return (int) last_index;
    }
  }

  return -1;
}

int string_find_non_blank_index(const char *self) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    if (!char_is_blank(self[i])) {
      return (int) i;
    }
  }

  return -1;
}

int string_find_last_non_blank_index(const char *self) {
  assert(self);

  for (size_t i = 0; i < string_length(self); i++) {
    size_t last_index = string_length(self) - 1 - i;
    if (!char_is_blank(self[last_index])) {
      return (int) last_index;
    }
  }

  return -1;
}

char *string_trim_left(region_t *region, const char *self) {
  return string_trim_start(region, self);
}

char *string_trim_right(region_t *region, const char *self) {
  return string_trim_end(region, self);
}

char *string_trim_start(region_t *region, const char *self) {
  assert(region);
  assert(self);

  int index = string_find_non_blank_index(self);
  if (index == -1) {
    return string_empty(region);
  }
  return string_substring(region, self, (size_t) index, string_length(self));
}

char *string_trim_end(region_t *region, const char *self) {
  assert(region);
  assert(self);

  int index = string_find_last_non_blank_index(self);
  if (index == -1) {
    return string_empty(region);
  }
  return string_substring(region, self, 0, (size_t) index + 1);
}

char *string_trim(region_t *region, const char *self) {
  assert(region);
  assert(self);

  int start = string_find_non_blank_index(self);
  if (start == -1) {
    return string_empty(region);
  }

  int end = string_find_last_non_blank_index(self);
  return string_substring(region, self, (size_t) start, (size_t) end + 1);
}

int string_find_substring_index(const char *self, const char *substring) {
  assert(self);
  assert(substring);

  char *pointer = strstr(self, substring);
  if (!pointer) return -1;
  return (int) (pointer - self);
}

bool string_contains(const char *self, const char *substring) {
  return string_find_substring_index(self, substring) != -1;
}

size_t string_count_char(const char *self, char ch) {
  assert(self);

  size_t count = 0;
  size_t length = strlen(self);
  for (size_t i = 0; i < length; i++) {
    if (self[i] == ch) count++;
  }

  return count;
}

bool string_has_char(const char *self, char ch) {
  return string_count_char(self, ch) > 0;
}

size_t string_count_substring(const char *self, const char *substring) {
  assert(self);
  assert(substring);

  size_t count = 0;
  size_t length = strlen(self);
  for (size_t i = 0; i < length; i++) {
    if (string_starts_with(self + i, substring)) count++;
  }

  return count;
}

char *string_to_lower_case(region_t *region, const char *self) {
  assert(region);
  assert(self);

  size_t length = string_length(self);
  char *result = region_alloc(region, length + 1);
  for (size_t i = 0; i < length; i++) {
    result[i] = (char) tolower((unsigned char) self[i]);
  }
  result[length] = '\0';
  return result;
}

char *string_to_upper_case(region_t *region, const char *self) {
  assert(region);
  assert(self);

  size_t length = string_length(self);
  char *result = region_alloc(region, length + 1);
  for (size_t i = 0; i < length; i++) {
    result[i] = (char) toupper((unsigned char) self[i]);
  }
  result[length] = '\0';
  return result;
}

bool string_equal_mod_case(const char *left, const char *right) {
  assert(left);
  assert(right);

  while (*left && *right) {
    if (tolower((unsigned char) *left) != tolower((unsigned char) *right)) {
      return false;
    }
    left++;
    right++;
  }

  return *left == '\0' && *right == '\0';
}

char *string_next_word(region_t *region, const char *self, size_t *cursor_pointer) {
  assert(region);
  assert(self);
  assert(cursor_pointer);

  size_t cursor = *cursor_pointer;

  while (self[cursor] != '\0') {
    if (char_is_blank(self[cursor])) {
      cursor++;
    } else {
      break;
    }
  }

  if (self[cursor] == '\0') {
    return NULL;
  }

  int index = string_find_blank_index(self + cursor);
  if (index != -1) {
    *cursor_pointer = cursor + (size_t) index + 1;
    return string_substring(region, self, cursor, cursor + (size_t) index);
  }

  *cursor_pointer = cursor + string_length(self + cursor);
  return string_copy(region, self + cursor);
}

char *string_next_line(region_t *region, const char *self, size_t *cursor_pointer) {
  assert(region);
  assert(self);
  assert(cursor_pointer);

  size_t cursor = *cursor_pointer;
  if (self[cursor] == '\0') {
    return NULL;
  }

  int index = string_find_char_index(self + cursor, '\n');
  if (index != -1) {
    *cursor_pointer += (size_t) index + 1;
    return string_substring(region, self, cursor, cursor + (size_t) index);
  }

  *cursor_pointer += string_length(self + cursor);
  return string_copy(region, self + cursor);
}

char *string_next_split(
  region_t *region,
  const char *self,
  const char *delimiter,
  size_t *cursor_pointer
) {
  assert(region);
  assert(self);
  assert(delimiter);
  assert(cursor_pointer);

  size_t cursor = *cursor_pointer;
  if (self[cursor] == '\0') {
    return NULL;
  }

  int index = string_find_substring_index(self + cursor, delimiter);
  if (index != -1) {
    *cursor_pointer += (size_t) index + string_length(delimiter);
    return string_substring(region, self, cursor, cursor + (size_t) index);
  }

  *cursor_pointer += string_length(self + cursor);
  return string_copy(region, self + cursor);
}

void print_string(const char *self) {
  assert(self);
  printf("%s", self);
}
