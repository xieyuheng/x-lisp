#include "index.h"
#include "internal.h"

bool can_consume_space(lexer_t *lexer) {
  return char_is_blank(lexer_next_char(lexer));
}

char *consume_space(region_t *region, lexer_t *lexer) {
  (void) region;
  lexer_forward(lexer, 1);
  return NULL;
}
