#include "index.h"

void utf8_iter_init(utf8_iter_t *self, const char *string) {
  assert(self);
  assert(string);

  self->cursor = 0;
  self->string = string;
}

code_point_t utf8_iter_current(utf8_iter_t *self) {
  assert(self);
  assert(self->string);

  if (self->string[self->cursor] == '\0') {
    return '\0';
  }
  return utf8_decode(self->string + self->cursor);
}

code_point_t utf8_iter_first(utf8_iter_t *self) {
  assert(self);
  assert(self->string);

  self->cursor = 0;
  if (self->string[self->cursor] == '\0') {
    return '\0';
  }
  return utf8_decode(self->string + self->cursor);
}

code_point_t utf8_iter_next(utf8_iter_t *self) {
  assert(self);
  assert(self->string);

  if (self->string[self->cursor] == '\0') {
    return '\0';
  }

  self->cursor += utf8_char_length(self->string[self->cursor]);
  if (self->string[self->cursor] == '\0') {
    return '\0';
  }
  return utf8_decode(self->string + self->cursor);
}
