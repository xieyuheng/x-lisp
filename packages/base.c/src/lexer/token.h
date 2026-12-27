#pragma once

bool is_symbol_token(const token_t *self);
bool is_string_token(const token_t *self);
bool is_int_token(const token_t *self);
bool is_float_token(const token_t *self);
bool is_bracket_start_token(const token_t *self);
bool is_bracket_end_token(const token_t *self);
bool is_quotation_mark_token(const token_t *self);
bool is_line_comment_token(const token_t *self);

const char *token_content(const token_t *self);
struct span_t token_span(const token_t *self);
