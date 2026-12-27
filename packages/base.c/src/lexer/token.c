#include "index.h"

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
