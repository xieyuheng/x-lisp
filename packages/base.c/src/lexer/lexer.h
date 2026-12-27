#pragma once

// Create a lexer in `region`.
//
// `region` owns the lexer object and is used for runtime intermediate
// allocations. `string` is borrowed and must stay valid while lexing.
// `line_comment_introducer` is also borrowed and may be NULL.
// `origin` is the initial position of `string` in the source file.
lexer_t *make_lexer(
  region_t *region,
  const char *string,
  const char *line_comment_introducer,
  struct position_t origin
);

struct position_t lexer_position(const lexer_t *self);

// Return the next non-ignored token, or NULL at end of input.
// `output_region` receives the token and its final content; runtime
// intermediates use the lexer region.
token_t *lexer_next_token(region_t *output_region, lexer_t *self);

// Lex all remaining input into a token list.
// `output_region` receives the list, tokens, and final token contents;
// runtime intermediates use the lexer region.
list_t *lexer_lex(region_t *output_region, lexer_t *self);
