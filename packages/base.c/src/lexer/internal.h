#pragma once

typedef enum {
  TOKEN_KIND_SYMBOL,
  TOKEN_KIND_STRING,
  TOKEN_KIND_INT,
  TOKEN_KIND_FLOAT,
  TOKEN_KIND_BRACKET_START,
  TOKEN_KIND_BRACKET_END,
  TOKEN_KIND_QUOTATION_MARK,
  TOKEN_KIND_LINE_COMMENT,
} token_kind_t;

struct token_t {
  token_kind_t kind;
  char *content;
  struct span_t span;
};

struct lexer_t {
  region_t *region;
  const char *string;
  size_t length;
  size_t cursor;
  struct position_t position;
  const char *line_comment_introducer;
};

typedef bool (can_consume_fn_t)(lexer_t *lexer);
typedef char *(consume_fn_t)(region_t *region, lexer_t *lexer);

struct consumer_t {
  bool is_ignored;
  token_kind_t kind;
  can_consume_fn_t *can_consume;
  consume_fn_t *consume;
};

extern struct consumer_t consumers[];
size_t consumer_count(void);

bool can_consume_space(lexer_t *lexer);
char *consume_space(region_t *region, lexer_t *lexer);

bool can_consume_quotation_mark(lexer_t *lexer);
char *consume_quotation_mark(region_t *region, lexer_t *lexer);

bool can_consume_bracket_end(lexer_t *lexer);
char *consume_bracket_end(region_t *region, lexer_t *lexer);

bool can_consume_bracket_start(lexer_t *lexer);
char *consume_bracket_start(region_t *region, lexer_t *lexer);

bool can_consume_line_comment(lexer_t *lexer);
char *consume_line_comment(region_t *region, lexer_t *lexer);

bool can_consume_string(lexer_t *lexer);
char *consume_string(region_t *region, lexer_t *lexer);

bool can_consume_float(lexer_t *lexer);
char *consume_float(region_t *region, lexer_t *lexer);

bool can_consume_int(lexer_t *lexer);
char *consume_int(region_t *region, lexer_t *lexer);

bool can_consume_symbol(lexer_t *lexer);
char *consume_symbol(region_t *region, lexer_t *lexer);

token_t *make_token(
  region_t *region,
  token_kind_t kind,
  char *content,
  struct span_t span
);

char lexer_next_char(const lexer_t *self);
char *lexer_next_char_string(region_t *region, lexer_t *self);
char *lexer_next_word_string(region_t *region, lexer_t *self);
bool lexer_is_finished(const lexer_t *self);
void lexer_forward(lexer_t *self, size_t count);

bool lexer_char_is_mark(const lexer_t *self, char c);
bool lexer_char_is_bracket_end(const lexer_t *self, char c);
bool lexer_char_is_bracket_start(const lexer_t *self, char c);
bool lexer_char_is_quotation_mark(const lexer_t *self, char c);
