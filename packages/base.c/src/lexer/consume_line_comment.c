#include "index.h"
#include "internal.h"

bool can_consume_line_comment(lexer_t *lexer) {
  if (!lexer->line_comment_introducer) return false;

  char *word = lexer_next_word_string(lexer->region, lexer);
  return string_starts_with(word, lexer->line_comment_introducer);
}

char *consume_line_comment(region_t *region, lexer_t *lexer) {
  buffer_t *buffer = make_buffer(lexer->region);

  while (true) {
    if (lexer_is_finished(lexer)) {
      break;
    }

    char c = lexer_next_char(lexer);
    if (c == '\n') {
      lexer_forward(lexer, 1);
      break;
    }

    write_char(buffer, c);
    lexer_forward(lexer, 1);
  }

  return buffer_to_string(region, buffer);
}
