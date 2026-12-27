#include "index.h"
#include "internal.h"

static bool lexer_word_is_float(const char *word) {
  assert(word);

  const char *cursor = word;
  if (*cursor == '+' || *cursor == '-') cursor++;

  bool has_digits = false;
  bool has_dot = false;
  bool has_exponent = false;

  while (char_is_digit(*cursor)) {
    cursor++;
    has_digits = true;
  }

  if (*cursor == '.') {
    has_dot = true;
    cursor++;
    while (char_is_digit(*cursor)) {
      cursor++;
      has_digits = true;
    }
  }

  if (!has_digits) return false;

  if (*cursor == 'e' || *cursor == 'E') {
    has_exponent = true;
    cursor++;
    if (*cursor == '+' || *cursor == '-') cursor++;
    if (!char_is_digit(*cursor)) return false;
    while (char_is_digit(*cursor)) cursor++;
  }

  if (!has_dot && !has_exponent) return false;
  return *cursor == '\0';
}

bool can_consume_float(lexer_t *lexer) {
  char *word = lexer_next_word_string(lexer->region, lexer);
  return lexer_word_is_float(word);
}

char *consume_float(region_t *region, lexer_t *lexer) {
  char *word = lexer_next_word_string(region, lexer);
  lexer_forward(lexer, string_length(word));
  return word;
}
