#pragma once

struct lexer_t {
  // Region that owns the lexer object and runtime intermediate allocations.
  region_t *region;
  // Borrowed source string; must outlive all lexing operations.
  const char *string;
  size_t length;
  // `cursor` counts bytes, while `position` counts characters,
  // so that a span index is a character index, not a byte index.
  size_t cursor;
  struct position_t position;
  // Borrowed line comment introducer; initialized to NULL by make_lexer.
  const char *line_comment_introducer;
};

// Create a lexer in `region`.
//
// `region` owns the lexer object and is used for runtime intermediate
// allocations. `string` is borrowed and must stay valid while lexing.
// `line_comment_introducer` is also borrowed and must stay valid while lexing.
lexer_t *make_lexer(region_t *region, const char *string);

char lexer_next_char(const lexer_t *self);
char *lexer_next_char_string(region_t *region, lexer_t *self);
char *lexer_next_word_string(region_t *region, lexer_t *self);

bool lexer_is_finished(const lexer_t *self);
void lexer_forward(lexer_t *self, size_t count);

// Consume and return one token.
//
// `region` is the output region: it receives the token and its final content.
// Runtime intermediates use `self->region`, so the output region stays clean.
// The lexer region and output region may be different and have different
// lifetimes. Passing the same region is valid but keeps intermediates there.
token_t *lexer_consume(region_t *region, lexer_t *self);

// Lex all remaining input into a list of tokens.
//
// `region` is the output region: it receives the token list, tokens, and final
// token contents. Runtime intermediates use `self->region`. After this call,
// the lexer region can usually be freed while the output region keeps results.
list_t *lexer_lex(region_t *region, lexer_t *self);

bool lexer_char_is_mark(const lexer_t *self, char c);
bool lexer_char_is_bracket_end(const lexer_t *self, char c);
bool lexer_char_is_bracket_start(const lexer_t *self, char c);
bool lexer_char_is_quotation_mark(const lexer_t *self, char c);
