#include "index.h"

struct text_t {
  region_t *region;
  size_t length;
  code_point_t *code_points;
  char *string;
};

static text_t *allocate_text(region_t *region, size_t length) {
  assert(region);

  text_t *self = region_alloc(region, sizeof(text_t));
  self->region = region;
  self->length = length;
  size_t capacity = length > 0 ? length : 1;
  self->code_points = region_alloc(region, capacity * sizeof(code_point_t));
  self->string = NULL;
  return self;
}

static char *text_build_string(text_t *self) {
  assert(self);

  char *string = region_alloc(self->region, self->length * 4 + 1);
  size_t cursor = 0;
  for (size_t i = 0; i < self->length; i++) {
    code_point_t code_point = text_get_code_point(self, i);
    utf8_encode_into(code_point, string + cursor);
    cursor += utf8_char_length(string[cursor]);
  }

  string[cursor] = '\0';
  return string;
}

text_t *make_text_take(region_t *region, char *string) {
  assert(region);
  assert(string);

  size_t length = utf8_string_length(string);
  text_t *text = allocate_text(region, length);
  text->string = string;

  utf8_iter_t iter;
  utf8_iter_init(&iter, string);
  code_point_t code_point = utf8_iter_first(&iter);
  size_t index = 0;
  while (code_point) {
    text->code_points[index] = code_point;
    code_point = utf8_iter_next(&iter);
    index++;
  }

  return text;
}

text_t *make_text(region_t *region, const char *string) {
  assert(region);
  assert(string);
  return make_text_take(region, string_copy(region, string));
}

region_t *text_region(const text_t *self) {
  assert(self);
  return self->region;
}

size_t text_length(const text_t *self) {
  assert(self);
  return self->length;
}

char *text_string(const text_t *self) {
  assert(self);
  return self->string;
}

code_point_t text_get_code_point(const text_t *self, size_t index) {
  assert(self);
  assert(index < self->length);
  return self->code_points[index];
}

bool text_equal(const text_t *left, const text_t *right) {
  assert(left);
  assert(right);

  if (left == right) return true;
  if (left->length != right->length) return false;
  return memcmp(
    left->code_points,
    right->code_points,
    left->length * sizeof(code_point_t)
  ) == 0;
}

text_t *text_copy(region_t *region, const text_t *self) {
  assert(region);
  assert(self);

  text_t *text = allocate_text(region, self->length);
  if (self->length > 0) {
    memcpy(
      text->code_points,
      self->code_points,
      self->length * sizeof(code_point_t)
    );
  }
  text->string = string_copy(region, self->string);
  return text;
}

text_t *text_append(region_t *region, const text_t *left, const text_t *right) {
  assert(region);
  assert(left);
  assert(right);

  size_t length = left->length + right->length;
  text_t *text = allocate_text(region, length);
  if (left->length > 0) {
    memcpy(
      text->code_points,
      left->code_points,
      left->length * sizeof(code_point_t)
    );
  }
  if (right->length > 0) {
    memcpy(
      text->code_points + left->length,
      right->code_points,
      right->length * sizeof(code_point_t)
    );
  }

  text->string = text_build_string(text);
  return text;
}

text_t *text_subtext(
  region_t *region,
  const text_t *self,
  size_t start,
  size_t end
) {
  assert(region);
  assert(self);
  assert(end >= start);
  assert(end <= text_length(self));

  size_t length = end - start;
  text_t *text = allocate_text(region, length);
  if (length > 0) {
    memcpy(
      text->code_points,
      self->code_points + start,
      length * sizeof(code_point_t)
    );
  }
  text->string = text_build_string(text);
  return text;
}
