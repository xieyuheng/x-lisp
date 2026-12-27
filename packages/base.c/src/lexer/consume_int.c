#include "index.h"
#include "internal.h"

bool can_consume_int(lexer_t *lexer) {
  char *word = lexer_next_word_string(lexer->region, lexer);
  return string_is_int(word);
}

char *consume_int(region_t *region, lexer_t *lexer) {
  char *word = lexer_next_word_string(region, lexer);
  lexer_forward(lexer, string_length(word));
  return word;
}
