#include "index.h"
#include "internal.h"

bool can_consume_float(lexer_t *lexer) {
  char *word = lexer_next_word_string(lexer->region, lexer);
  return string_is_double(word);
}

char *consume_float(region_t *region, lexer_t *lexer) {
  char *word = lexer_next_word_string(region, lexer);
  lexer_forward(lexer, string_length(word));
  return word;
}
