#include "index.h"

typedef enum {
  NULL_JSON_KIND,
  BOOL_JSON_KIND,
  NUMBER_JSON_KIND,
  STRING_JSON_KIND,
  ARRAY_JSON_KIND,
  OBJECT_JSON_KIND,
} json_kind_t;

struct json_t {
  json_kind_t kind;
  union {
    bool bool_value;
    double number_value;
    char *string_content;
    array_t *array;
    record_t *object;
  } as;
};

static json_t *make_json(region_t *region, json_kind_t kind) {
  assert(region);

  json_t *self = region_alloc(region, sizeof(json_t));
  self->kind = kind;
  return self;
}

json_t *make_null_json(region_t *region) {
  return make_json(region, NULL_JSON_KIND);
}

json_t *make_bool_json(region_t *region, bool value) {
  json_t *self = make_json(region, BOOL_JSON_KIND);
  self->as.bool_value = value;
  return self;
}

json_t *make_number_json(region_t *region, double value) {
  json_t *self = make_json(region, NUMBER_JSON_KIND);
  self->as.number_value = value;
  return self;
}

json_t *make_string_json(region_t *region, const char *content) {
  assert(content);

  json_t *self = make_json(region, STRING_JSON_KIND);
  self->as.string_content = string_copy(region, content);
  return self;
}

json_t *make_array_json(region_t *region) {
  json_t *self = make_json(region, ARRAY_JSON_KIND);
  self->as.array = make_array(region);
  return self;
}

void array_json_push(json_t *self, const json_t *element) {
  assert(is_array_json(self));
  assert(element);
  array_push(self->as.array, (void *) element);
}

void array_json_put(
  json_t *self,
  size_t index,
  const json_t *element
) {
  assert(is_array_json(self));
  assert(index < array_length(self->as.array));
  assert(element);
  array_put(self->as.array, index, (void *) element);
}

json_t *make_object_json(region_t *region) {
  json_t *self = make_json(region, OBJECT_JSON_KIND);
  self->as.object = make_record(region);
  return self;
}

void object_json_put(
  json_t *self,
  const char *key,
  const json_t *value
) {
  assert(is_object_json(self));
  assert(key);
  assert(value);
  record_put(self->as.object, key, (void *) value);
}

static _Noreturn void json_parse_error(const char *message) {
  fprintf(stderr, "%s\n", message);
  exit(1);
}

static token_t *pop_token(list_t *tokens) {
  if (list_is_empty(tokens)) {
    json_parse_error("unexpected end of JSON input");
  }
  return list_pop_front(tokens);
}

static token_t *peek_token(list_t *tokens) {
  if (list_is_empty(tokens)) return NULL;
  return list_first(tokens);
}

static bool json_number_is_valid(const char *self) {
  assert(self);

  const char *cursor = self;
  if (*cursor == '-') cursor++;

  if (*cursor == '0') {
    cursor++;
    if (char_is_digit(*cursor)) return false;
  } else if (*cursor >= '1' && *cursor <= '9') {
    while (char_is_digit(*cursor)) cursor++;
  } else {
    return false;
  }

  if (*cursor == '.') {
    cursor++;
    if (!char_is_digit(*cursor)) return false;
    while (char_is_digit(*cursor)) cursor++;
  }

  if (*cursor == 'e' || *cursor == 'E') {
    cursor++;
    if (*cursor == '+' || *cursor == '-') cursor++;
    if (!char_is_digit(*cursor)) return false;
    while (char_is_digit(*cursor)) cursor++;
  }

  return *cursor == '\0';
}

static json_t *parse_value(
  region_t *region,
  region_t *temp,
  list_t *tokens
);

static json_t *parse_array(
  region_t *region,
  region_t *temp,
  list_t *tokens
) {
  json_t *array = make_array_json(region);

  token_t *first = peek_token(tokens);
  if (!first) json_parse_error("unexpected end of JSON input");
  if (is_bracket_end_token(first) &&
      string_equal(token_content(first), "]")) {
    list_pop_front(tokens);
    return array;
  }

  while (true) {
    array_json_push(array, parse_value(region, temp, tokens));

    token_t *separator = pop_token(tokens);
    if (is_bracket_end_token(separator) &&
        string_equal(token_content(separator), "]")) {
      break;
    }
    if (is_quotation_mark_token(separator) &&
        string_equal(token_content(separator), ",")) {
      continue;
    }

    json_parse_error("expected ',' or ']' in JSON array");
  }

  return array;
}

static json_t *parse_object(
  region_t *region,
  region_t *temp,
  list_t *tokens
) {
  json_t *object = make_object_json(region);

  token_t *first = peek_token(tokens);
  if (!first) json_parse_error("unexpected end of JSON input");
  if (is_bracket_end_token(first) &&
      string_equal(token_content(first), "}")) {
    list_pop_front(tokens);
    return object;
  }

  while (true) {
    token_t *key_token = pop_token(tokens);
    if (!is_string_token(key_token)) {
      json_parse_error("object key must be a string");
    }

    token_t *colon = pop_token(tokens);
    if (!(is_symbol_token(colon) &&
          string_equal(token_content(colon), ":"))) {
      json_parse_error("expected ':' after object key");
    }

    json_t *value = parse_value(region, temp, tokens);
    object_json_put(object, token_content(key_token), value);

    token_t *separator = pop_token(tokens);
    if (is_bracket_end_token(separator) &&
        string_equal(token_content(separator), "}")) {
      break;
    }
    if (is_quotation_mark_token(separator) &&
        string_equal(token_content(separator), ",")) {
      continue;
    }

    json_parse_error("expected ',' or '}' in JSON object");
  }

  return object;
}

static json_t *parse_value(
  region_t *region,
  region_t *temp,
  list_t *tokens
) {
  token_t *token = pop_token(tokens);

  if (is_string_token(token)) {
    return make_string_json(region, token_content(token));
  }

  if (is_int_token(token) || is_float_token(token)) {
    const char *content = token_content(token);
    if (!json_number_is_valid(content)) {
      json_parse_error("invalid JSON number");
    }
    return make_number_json(region, string_parse_double(content));
  }

  if (is_symbol_token(token)) {
    const char *content = token_content(token);
    if (string_equal(content, "null")) {
      return make_null_json(region);
    }
    if (string_equal(content, "true")) {
      return make_bool_json(region, true);
    }
    if (string_equal(content, "false")) {
      return make_bool_json(region, false);
    }
    if (string_equal(content, ":")) {
      json_parse_error("unexpected colon in JSON value position");
    }
    json_parse_error("unexpected symbol in JSON");
  }

  if (is_bracket_start_token(token)) {
    const char *content = token_content(token);
    if (string_equal(content, "[")) {
      return parse_array(region, temp, tokens);
    }
    if (string_equal(content, "{")) {
      return parse_object(region, temp, tokens);
    }
    json_parse_error("unexpected bracket start in JSON");
  }

  if (is_bracket_end_token(token)) {
    json_parse_error("unexpected bracket end in JSON");
  }

  if (is_line_comment_token(token)) {
    json_parse_error("JSON does not support comments");
  }

  json_parse_error("unexpected token in JSON");
}

json_t *parse_json(region_t *region, const char *source) {
  assert(region);
  assert(source);

  region_t *temp = make_region();
  lexer_t *lexer = make_lexer(temp, source, NULL, zero_position());
  list_t *tokens = lexer_lex(temp, lexer);

  if (list_is_empty(tokens)) {
    json_parse_error("empty JSON input");
  }

  json_t *result = parse_value(region, temp, tokens);

  if (!list_is_empty(tokens)) {
    json_parse_error("trailing token after JSON value");
  }

  region_free(temp);
  return result;
}

bool is_null_json(const json_t *self) {
  assert(self);
  return self->kind == NULL_JSON_KIND;
}

bool is_bool_json(const json_t *self) {
  assert(self);
  return self->kind == BOOL_JSON_KIND;
}

bool is_number_json(const json_t *self) {
  assert(self);
  return self->kind == NUMBER_JSON_KIND;
}

bool is_string_json(const json_t *self) {
  assert(self);
  return self->kind == STRING_JSON_KIND;
}

bool is_array_json(const json_t *self) {
  assert(self);
  return self->kind == ARRAY_JSON_KIND;
}

bool is_object_json(const json_t *self) {
  assert(self);
  return self->kind == OBJECT_JSON_KIND;
}

bool bool_json_value(const json_t *self) {
  assert(is_bool_json(self));
  return self->as.bool_value;
}

double number_json_value(const json_t *self) {
  assert(is_number_json(self));
  return self->as.number_value;
}

const char *string_json_content(const json_t *self) {
  assert(is_string_json(self));
  return self->as.string_content;
}

size_t array_json_length(const json_t *self) {
  assert(is_array_json(self));
  return array_length(self->as.array);
}

const json_t *array_json_get(const json_t *self, size_t index) {
  assert(is_array_json(self));
  return (const json_t *) array_get(self->as.array, index);
}

size_t object_json_length(const json_t *self) {
  assert(is_object_json(self));
  return record_length(self->as.object);
}

const json_t *object_json_get(const json_t *self, const char *key) {
  assert(is_object_json(self));
  assert(key);
  return (const json_t *) record_get(self->as.object, key);
}

static const hash_entry_t *object_json_entry_at(
  const json_t *self,
  size_t index
) {
  assert(is_object_json(self));
  assert(index < object_json_length(self));

  record_iter_t iter;
  record_iter_init(&iter, self->as.object);

  const hash_entry_t *entry = NULL;
  for (size_t i = 0; i <= index; i++) {
    entry = record_iter_next_entry(&iter);
  }

  assert(entry);
  return entry;
}

const char *object_json_key_at(const json_t *self, size_t index) {
  return (const char *) object_json_entry_at(self, index)->key;
}

const json_t *object_json_value_at(const json_t *self, size_t index) {
  return (const json_t *) object_json_entry_at(self, index)->value;
}

static void write_json_escaped_content(
  buffer_t *buffer,
  const char *content
) {
  assert(buffer);
  assert(content);

  for (const char *cursor = content; *cursor; cursor++) {
    switch (*cursor) {
    case '"': write_string(buffer, "\\\""); break;
    case '\\': write_string(buffer, "\\\\"); break;
    case '\b': write_string(buffer, "\\b"); break;
    case '\f': write_string(buffer, "\\f"); break;
    case '\n': write_string(buffer, "\\n"); break;
    case '\r': write_string(buffer, "\\r"); break;
    case '\t': write_string(buffer, "\\t"); break;
    default: write_char(buffer, *cursor); break;
    }
  }
}

static void write_json_string(buffer_t *buffer, const char *content) {
  assert(buffer);
  assert(content);

  write_string(buffer, "\"");
  write_json_escaped_content(buffer, content);
  write_string(buffer, "\"");
}

static void write_json_number(buffer_t *buffer, double value) {
  assert(buffer);

  char string[64];
  int length = snprintf(string, sizeof string, "%.17g", value);
  assert(length > 0);
  assert((size_t) length < sizeof string);

  if (!json_number_is_valid(string)) {
    json_parse_error("invalid JSON number");
  }

  write_string(buffer, string);
}

static void write_json_array(buffer_t *buffer, const json_t *self) {
  write_string(buffer, "[");

  size_t length = array_length(self->as.array);
  for (size_t i = 0; i < length; i++) {
    if (i > 0) write_string(buffer, ", ");
    write_json(buffer, array_get(self->as.array, i));
  }

  write_string(buffer, "]");
}

static void write_json_object(buffer_t *buffer, const json_t *self) {
  write_string(buffer, "{");

  record_iter_t iter;
  record_iter_init(&iter, self->as.object);

  const hash_entry_t *entry = record_iter_next_entry(&iter);
  bool first = true;
  while (entry) {
    if (!first) write_string(buffer, ", ");
    first = false;

    write_json_string(buffer, (const char *) entry->key);
    write_string(buffer, ": ");
    write_json(buffer, (const json_t *) entry->value);

    entry = record_iter_next_entry(&iter);
  }

  write_string(buffer, "}");
}

void write_json(buffer_t *buffer, const json_t *self) {
  assert(buffer);
  assert(self);

  switch (self->kind) {
  case NULL_JSON_KIND:
    write_string(buffer, "null");
    return;
  case BOOL_JSON_KIND:
    write_string(buffer, self->as.bool_value ? "true" : "false");
    return;
  case NUMBER_JSON_KIND:
    write_json_number(buffer, self->as.number_value);
    return;
  case STRING_JSON_KIND:
    write_json_string(buffer, self->as.string_content);
    return;
  case ARRAY_JSON_KIND:
    write_json_array(buffer, self);
    return;
  case OBJECT_JSON_KIND:
    write_json_object(buffer, self);
    return;
  }

  json_parse_error("unknown JSON kind");
}
