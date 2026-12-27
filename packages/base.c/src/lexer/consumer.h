#pragma once

// `can_consume` may allocate runtime intermediates from `lexer->region`.
typedef bool (can_consume_fn_t)(lexer_t *lexer);

// `consume` must allocate final token content in `region`, which is the
// output region passed to lexer_consume. Intermediate allocations may use
// `lexer->region`.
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
