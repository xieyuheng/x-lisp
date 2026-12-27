#include "index.h"
#include "internal.h"

lexer_t *make_lexer(
  region_t *region,
  const char *string,
  const char *line_comment_introducer,
  struct position_t origin
) {
  assert(region);
  assert(string);

  lexer_t *self = region_alloc(region, sizeof(lexer_t));
  self->region = region;
  self->string = string;
  self->length = string_length(string);
  self->cursor = 0;
  self->position = origin;
  self->line_comment_introducer = line_comment_introducer;
  return self;
}

struct position_t lexer_position(const lexer_t *self) {
  assert(self);
  return self->position;
}

char lexer_next_char(const lexer_t *self) {
  assert(self);
  return self->string[self->cursor];
}

char *lexer_next_char_string(region_t *region, lexer_t *self) {
  assert(region);
  assert(self);

  char *content = region_alloc(region, 2);
  content[0] = self->string[self->cursor];
  content[1] = '\0';
  return content;
}

char *lexer_next_word_string(region_t *region, lexer_t *self) {
  assert(region);
  assert(self);

  size_t start = self->cursor;
  size_t end = start;
  while (end < self->length &&
         !char_is_blank(self->string[end]) &&
         !lexer_char_is_mark(self, self->string[end])) {
    end++;
  }

  size_t length = end - start;
  char *word = region_alloc(region, length + 1);
  memcpy(word, self->string + start, length);
  word[length] = '\0';
  return word;
}

bool lexer_is_finished(const lexer_t *self) {
  assert(self);
  return self->cursor >= self->length;
}

void lexer_forward(lexer_t *self, size_t count) {
  assert(self);

  while (!lexer_is_finished(self) && count > 0) {
    count--;
    char c = self->string[self->cursor];
    self->cursor++;
    // only a leading byte starts a character
    if (((uint8_t) c & 0xC0) != 0x80) {
      self->position = position_forward_char(self->position, c);
    }
  }
}

static token_t *lexer_consume_once(region_t *region, lexer_t *self) {
  for (size_t i = 0; i < consumer_count(); i++) {
    struct consumer_t consumer = consumers[i];
    if (consumer.can_consume(self)) {
      struct position_t start = self->position;
      char *content = consumer.consume(region, self);
      struct position_t end = self->position;
      if (consumer.is_ignored) {
        return NULL;
      }

      struct span_t span = { .start = start, .end = end };
      return make_token(region, consumer.kind, content, span);
    }
  }

  fprintf(stderr, "can not consume char: %c\n", lexer_next_char(self));
  exit(1);
}

token_t *lexer_next_token(region_t *region, lexer_t *self) {
  assert(region);
  assert(self);

  while (!lexer_is_finished(self)) {
    token_t *token = lexer_consume_once(region, self);
    if (token) return token;
  }

  return NULL;
}

list_t *lexer_lex(region_t *region, lexer_t *self) {
  assert(region);
  assert(self);

  list_t *tokens = make_list(region);
  token_t *token = lexer_next_token(region, self);
  while (token) {
    list_push(tokens, token);
    token = lexer_next_token(region, self);
  }

  return tokens;
}

bool lexer_char_is_mark(const lexer_t *self, char c) {
  return lexer_char_is_quotation_mark(self, c) ||
         lexer_char_is_bracket_start(self, c) ||
         lexer_char_is_bracket_end(self, c);
}

bool lexer_char_is_quotation_mark(const lexer_t *self, char c) {
  (void) self;
  return (c == '\'') || (c == '`') || (c == ',');
}

bool lexer_char_is_bracket_start(const lexer_t *self, char c) {
  (void) self;
  return c == '(' || c == '[' || c == '{';
}

bool lexer_char_is_bracket_end(const lexer_t *self, char c) {
  (void) self;
  return c == ')' || c == ']' || c == '}';
}
