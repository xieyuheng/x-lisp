#include "index.h"
#include "internal.h"

struct consumer_t consumers[] = {
  // The order matters.
  {
    .is_ignored = true,
    .can_consume = can_consume_space,
    .consume = consume_space,
  },
  {
    .kind = TOKEN_KIND_QUOTATION_MARK,
    .can_consume = can_consume_quotation_mark,
    .consume = consume_quotation_mark,
  },
  {
    .kind = TOKEN_KIND_BRACKET_START,
    .can_consume = can_consume_bracket_start,
    .consume = consume_bracket_start,
  },
  {
    .kind = TOKEN_KIND_BRACKET_END,
    .can_consume = can_consume_bracket_end,
    .consume = consume_bracket_end,
  },
  {
    .kind = TOKEN_KIND_LINE_COMMENT,
    .can_consume = can_consume_line_comment,
    .consume = consume_line_comment,
  },
  {
    .kind = TOKEN_KIND_STRING,
    .can_consume = can_consume_string,
    .consume = consume_string,
  },
  {
    .kind = TOKEN_KIND_INT,
    .can_consume = can_consume_int,
    .consume = consume_int,
  },
  {
    .kind = TOKEN_KIND_FLOAT,
    .can_consume = can_consume_float,
    .consume = consume_float,
  },
  {
    .kind = TOKEN_KIND_SYMBOL,
    .can_consume = can_consume_symbol,
    .consume = consume_symbol,
  },
};

size_t consumer_count(void) {
  return sizeof(consumers) / sizeof(consumers[0]);
}
