#pragma once

char *string_copy(region_t *region, const char *self);
size_t string_length(const char *self);
char *string_empty(region_t *region);
bool string_equal(const char *left, const char *right);
bool string_is_empty(const char *self);
bool string_is_blank(const char *self);
hash_code_t string_hash_code(const char *self);

bool string_is_int_with_base(const char *self, size_t base);
bool string_is_int(const char *self);
int64_t string_parse_int_with_base(const char *self, size_t base);
uint64_t string_parse_uint_with_base(const char *self, size_t base);
int64_t string_parse_int(const char *self);
uint64_t string_parse_uint(const char *self);

bool string_is_double(const char *self);
double string_parse_double(const char *self);

bool string_starts_with(const char *self, const char *prefix);
bool string_ends_with(const char *self, const char *postfix);

char *string_append(region_t *region, const char *left, const char *right);
char *string_substring(region_t *region, const char *self, size_t start, size_t end);

int string_find_char_index(const char *self, char ch);
int string_find_last_char_index(const char *self, char ch);

int string_find_blank_index(const char *self);
int string_find_last_blank_index(const char *self);

int string_find_non_blank_index(const char *self);
int string_find_last_non_blank_index(const char *self);

char *string_trim_left(region_t *region, const char *self);
char *string_trim_right(region_t *region, const char *self);
char *string_trim_start(region_t *region, const char *self);
char *string_trim_end(region_t *region, const char *self);
char *string_trim(region_t *region, const char *self);

int string_find_substring_index(const char *self, const char *substring);
bool string_contains(const char *self, const char *substring);

size_t string_count_char(const char *self, char ch);
bool string_has_char(const char *self, char ch);
size_t string_count_substring(const char *self, const char *substring);
char *string_to_lower_case(region_t *region, const char *self);
char *string_to_upper_case(region_t *region, const char *self);
bool string_equal_mod_case(const char *left, const char *right);

char *string_next_word(region_t *region, const char *self, size_t *cursor_pointer);
char *string_next_line(region_t *region, const char *self, size_t *cursor_pointer);
char *string_next_split(
  region_t *region,
  const char *self,
  const char *delimiter,
  size_t *cursor_pointer
);

void print_string(const char *self);
