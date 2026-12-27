#include "index.h"
#include "internal.h"

token_t *make_token(
  region_t *region,
  token_kind_t kind,
  char *content,
  struct span_t span
) {
  assert(region);
  assert(content);

  token_t *self = region_alloc(region, sizeof(token_t));
  self->kind = kind;
  self->content = content;
  self->span = span;
  return self;
}

bool token_is_symbol(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_SYMBOL;
}

bool token_is_string(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_STRING;
}

bool token_is_int(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_INT;
}

bool token_is_float(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_FLOAT;
}

bool token_is_bracket_start(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_BRACKET_START;
}

bool token_is_bracket_end(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_BRACKET_END;
}

bool token_is_quotation_mark(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_QUOTATION_MARK;
}

bool token_is_line_comment(const token_t *self) {
  assert(self);
  return self->kind == TOKEN_KIND_LINE_COMMENT;
}

const char *token_content(const token_t *self) {
  assert(self);
  return self->content;
}

struct span_t token_span(const token_t *self) {
  assert(self);
  return self->span;
}
