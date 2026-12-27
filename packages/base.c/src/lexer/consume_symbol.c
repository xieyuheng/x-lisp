#include "index.h"
#include "internal.h"

bool can_consume_symbol(lexer_t *lexer) {
  (void) lexer;
  return true;
}

char *consume_symbol(region_t *region, lexer_t *lexer) {
  buffer_t *buffer = make_buffer(lexer->region);

  while (!lexer_is_finished(lexer) &&
         !char_is_blank(lexer_next_char(lexer)) &&
         !lexer_char_is_mark(lexer, lexer_next_char(lexer))) {
    write_char(buffer, lexer_next_char(lexer));
    lexer_forward(lexer, 1);
  }

  return buffer_to_string(region, buffer);
}
