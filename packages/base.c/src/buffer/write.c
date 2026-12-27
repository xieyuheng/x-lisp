#include "index.h"

void write_template(buffer_t *buffer, const char *template, ...) {
  va_list args;
  va_start(args, template);

  va_list args_copy;
  va_copy(args_copy, args);
  int expected_length = vsnprintf(NULL, 0, template, args_copy);
  assert(expected_length != -1);
  va_end(args_copy);

  size_t length = buffer_length(buffer);
  buffer_ensure_capacity(buffer, length + (size_t) expected_length + 1);
  buffer_seek(buffer, length + (size_t) expected_length);

  char *string = (char *) buffer_raw_bytes(buffer) + length;
  int written = vsnprintf(string, (size_t) expected_length + 1, template, args);
  assert(written != -1);
  va_end(args);
}

void write_int(buffer_t *buffer, int64_t n) {
  write_template(buffer, "%" PRId64, n);
}

void write_uint(buffer_t *buffer, uint64_t n) {
  write_template(buffer, "%" PRIu64, n);
}

void write_char(buffer_t *self, char c) {
  buffer_append_byte(self, (uint8_t) c);
}

void write_newline(buffer_t *self) {
  write_char(self, '\n');
}

void write_string(buffer_t *self, const char *string) {
  assert(self);
  assert(string);
  buffer_append_bytes(
    self,
    (const uint8_t *) string,
    strlen(string)
  );
}

void write_substring(
  buffer_t *self,
  const char *string,
  size_t start,
  size_t end
) {
  assert(self);
  assert(string);
  assert(start <= end);
  assert(end <= strlen(string));
  buffer_append_bytes(
    self,
    (const uint8_t *) string + start,
    end - start
  );
}
