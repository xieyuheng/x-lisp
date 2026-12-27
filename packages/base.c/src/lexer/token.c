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

bool is_symbol_token(const token_t *self) {
  assert(self);
  return self->kind == SYMBOL_TOKEN_KIND;
}

bool is_string_token(const token_t *self) {
  assert(self);
  return self->kind == STRING_TOKEN_KIND;
}

bool is_int_token(const token_t *self) {
  assert(self);
  return self->kind == INT_TOKEN_KIND;
}

bool is_float_token(const token_t *self) {
  assert(self);
  return self->kind == FLOAT_TOKEN_KIND;
}

bool is_bracket_start_token(const token_t *self) {
  assert(self);
  return self->kind == BRACKET_START_TOKEN_KIND;
}

bool is_bracket_end_token(const token_t *self) {
  assert(self);
  return self->kind == BRACKET_END_TOKEN_KIND;
}

bool is_quotation_mark_token(const token_t *self) {
  assert(self);
  return self->kind == QUOTATION_MARK_TOKEN_KIND;
}

bool is_line_comment_token(const token_t *self) {
  assert(self);
  return self->kind == LINE_COMMENT_TOKEN_KIND;
}

const char *token_content(const token_t *self) {
  assert(self);
  return self->content;
}

struct span_t token_span(const token_t *self) {
  assert(self);
  return self->span;
}
