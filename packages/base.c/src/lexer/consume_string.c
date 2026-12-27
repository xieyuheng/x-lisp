#include "index.h"
#include "internal.h"

bool can_consume_string(lexer_t *lexer) {
  return lexer_next_char(lexer) == '"';
}

char *consume_string(region_t *region, lexer_t *lexer) {
  lexer_forward(lexer, 1); // over the starting '"'

  buffer_t *buffer = make_buffer(lexer->region);

  while (true) {
    if (lexer_is_finished(lexer)) {
      fprintf(stderr, "double quoted string mismatch\n");
      exit(1);
    }

    if (lexer_next_char(lexer) == '"') {
      lexer_forward(lexer, 1); // over the ending '"'
      break;
    }

    char c = lexer_next_char(lexer);
    if (c == '\\') {
      lexer_forward(lexer, 1);

      c = lexer_next_char(lexer);
      // escape char from: https://www.json.org/json-en.html
      if (c == 'n') write_char(buffer, '\n');
      else if (c == 't') write_char(buffer, '\t');
      else if (c == 'b') write_char(buffer, '\b');
      else if (c == 'f') write_char(buffer, '\f');
      else if (c == 'r') write_char(buffer, '\r');
      else if (c == '0') write_char(buffer, '\0');
      else if (c == '"') write_char(buffer, '"');
      else if (c == '\\') write_char(buffer, '\\');
      else {
        fprintf(stderr, "unknown escape char: %c\n", c);
        exit(1);
      }

      lexer_forward(lexer, 1);
    } else {
      write_char(buffer, c);
      lexer_forward(lexer, 1);
    }
  }

  return buffer_to_string(region, buffer);
}
