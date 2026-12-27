#pragma once

bool token_is_symbol(const token_t *self);
bool token_is_string(const token_t *self);
bool token_is_int(const token_t *self);
bool token_is_float(const token_t *self);
bool token_is_bracket_start(const token_t *self);
bool token_is_bracket_end(const token_t *self);
bool token_is_quotation_mark(const token_t *self);
bool token_is_line_comment(const token_t *self);

const char *token_content(const token_t *self);
struct span_t token_span(const token_t *self);
