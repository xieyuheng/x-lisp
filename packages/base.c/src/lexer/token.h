#pragma once

typedef enum {
  SYMBOL_TOKEN,
  STRING_TOKEN,
  INT_TOKEN,
  FLOAT_TOKEN,
  BRACKET_START_TOKEN,
  BRACKET_END_TOKEN,
  QUOTATION_MARK_TOKEN,
  LINE_COMMENT_TOKEN,
} token_kind_t;

struct token_t {
  token_kind_t kind;
  // Allocated from the output region passed to lexer_consume/lexer_lex.
  char *content;
  struct span_t span;
};

token_t *make_token(
  region_t *region,
  token_kind_t kind,
  char *content,
  struct span_t span
);
