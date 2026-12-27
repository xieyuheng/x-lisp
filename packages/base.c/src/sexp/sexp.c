#include "index.h"

typedef enum {
  SYMBOL_SEXP_KIND,
  STRING_SEXP_KIND,
  INT_SEXP_KIND,
  FLOAT_SEXP_KIND,
  LIST_SEXP_KIND,
} sexp_kind_t;

struct sexp_t {
  sexp_kind_t kind;
  struct source_location_t location;
  union {
    char *symbol;
    char *string;
    int64_t int_value;
    double float_value;
    struct {
      size_t length;
      const sexp_t **elements;
    } list;
  } as;
};

struct sexp_document_t {
  region_t *region;
  struct source_location_t location;
  const sexp_t **forms;
  size_t length;
};

static struct source_location_t location_of(
  const char *pathname,
  struct span_t span
) {
  return (struct source_location_t) {
    .pathname = pathname,
    .span = span,
  };
}

static sexp_t *make_sexp(
  region_t *region,
  sexp_kind_t kind,
  struct source_location_t location
) {
  assert(region);

  sexp_t *self = region_alloc(region, sizeof(sexp_t));
  self->kind = kind;
  self->location = location;
  memset(&self->as, 0, sizeof(self->as));
  return self;
}

static sexp_t *make_symbol_sexp(
  region_t *region,
  const char *content,
  const char *pathname,
  struct span_t span
) {
  sexp_t *self = make_sexp(region, SYMBOL_SEXP_KIND, location_of(pathname, span));
  self->as.symbol = string_copy(region, content);
  return self;
}

static sexp_t *make_string_sexp(
  region_t *region,
  const char *content,
  const char *pathname,
  struct span_t span
) {
  sexp_t *self = make_sexp(region, STRING_SEXP_KIND, location_of(pathname, span));
  self->as.string = string_copy(region, content);
  return self;
}

static sexp_t *make_int_sexp(
  region_t *region,
  int64_t value,
  const char *pathname,
  struct span_t span
) {
  sexp_t *self = make_sexp(region, INT_SEXP_KIND, location_of(pathname, span));
  self->as.int_value = value;
  return self;
}

static sexp_t *make_float_sexp(
  region_t *region,
  double value,
  const char *pathname,
  struct span_t span
) {
  sexp_t *self = make_sexp(region, FLOAT_SEXP_KIND, location_of(pathname, span));
  self->as.float_value = value;
  return self;
}

static sexp_t *make_list_sexp(
  region_t *region,
  const sexp_t **elements,
  size_t length,
  const char *pathname,
  struct span_t span
) {
  sexp_t *self = make_sexp(region, LIST_SEXP_KIND, location_of(pathname, span));
  self->as.list.elements = elements;
  self->as.list.length = length;
  return self;
}

static const sexp_t **copy_elements(
  region_t *region,
  array_t *temp_elements
) {
  size_t length = array_length(temp_elements);
  if (length == 0) return NULL;

  const sexp_t **elements = region_alloc(
    region,
    length * sizeof(const sexp_t *)
  );
  for (size_t i = 0; i < length; i++) {
    elements[i] = array_get(temp_elements, i);
  }
  return elements;
}

static _Noreturn void sexp_parse_error(
  const char *pathname,
  struct span_t span,
  const char *message
) {
  fprintf(
    stderr,
    "%s:%zu:%zu -- %s\n",
    pathname,
    span.start.row + 1,
    span.start.column + 1,
    message
  );
  exit(1);
}

static void ignore_line_comments(list_t *tokens) {
  while (!list_is_empty(tokens)) {
    token_t *token = list_first(tokens);
    if (!is_line_comment_token(token)) return;
    list_pop_front(tokens);
  }
}

static sexp_t *for_sexp(
  region_t *region,
  const char *pathname,
  region_t *temp,
  list_t *tokens,
  struct span_t fallback_span
);

static sexp_t *for_list_sexp(
  region_t *region,
  const char *pathname,
  region_t *temp,
  list_t *tokens,
  token_t *open_token,
  const char *close_content,
  const char *head_content
) {
  struct span_t open_span = token_span(open_token);
  array_t *elements = make_array(temp);
  if (head_content) {
    array_push(
      elements,
      make_symbol_sexp(region, head_content, pathname, open_span)
    );
  }

  while (true) {
    ignore_line_comments(tokens);
    if (list_is_empty(tokens)) {
      sexp_parse_error(pathname, open_span, "unexpected end of input");
    }

    token_t *next = list_first(tokens);
    if (is_bracket_end_token(next)) {
      token_t *close_token = list_pop_front(tokens);
      if (!string_equal(token_content(close_token), close_content)) {
        sexp_parse_error(
          pathname,
          token_span(close_token),
          "bracket end mismatch"
        );
      }

      struct span_t span = span_union(open_span, token_span(close_token));
      return make_list_sexp(
        region,
        copy_elements(region, elements),
        array_length(elements),
        pathname,
        span
      );
    }

    sexp_t *element = for_sexp(
      region,
      pathname,
      temp,
      tokens,
      token_span(next)
    );
    array_push(elements, element);
  }
}

static sexp_t *for_sexp(
  region_t *region,
  const char *pathname,
  region_t *temp,
  list_t *tokens,
  struct span_t fallback_span
) {
  ignore_line_comments(tokens);
  if (list_is_empty(tokens)) {
    sexp_parse_error(pathname, fallback_span, "unexpected end of input");
  }

  token_t *token = list_pop_front(tokens);
  struct span_t span = token_span(token);

  if (is_symbol_token(token)) {
    return make_symbol_sexp(
      region,
      token_content(token),
      pathname,
      span
    );
  }

  if (is_string_token(token)) {
    return make_string_sexp(
      region,
      token_content(token),
      pathname,
      span
    );
  }

  if (is_int_token(token)) {
    return make_int_sexp(
      region,
      string_parse_int(token_content(token)),
      pathname,
      span
    );
  }

  if (is_float_token(token)) {
    return make_float_sexp(
      region,
      string_parse_double(token_content(token)),
      pathname,
      span
    );
  }

  if (is_quotation_mark_token(token)) {
    const char *mark = token_content(token);
    const char *head_content = NULL;
    if (string_equal(mark, "'")) {
      head_content = "@quote";
    } else if (string_equal(mark, "`")) {
      head_content = "@quasiquote";
    } else if (string_equal(mark, ",")) {
      head_content = "@unquote";
    } else {
      sexp_parse_error(pathname, span, "unexpected quotation mark");
    }

    sexp_t *operand = for_sexp(
      region,
      pathname,
      temp,
      tokens,
      span
    );
    sexp_t *head = make_symbol_sexp(
      region,
      head_content,
      pathname,
      span
    );

    const sexp_t **elements = region_alloc(
      region,
      2 * sizeof(const sexp_t *)
    );
    elements[0] = head;
    elements[1] = operand;

    struct span_t full_span = span_union(span, operand->location.span);
    return make_list_sexp(region, elements, 2, pathname, full_span);
  }

  if (is_bracket_start_token(token)) {
    const char *open = token_content(token);
    if (string_equal(open, "(")) {
      return for_list_sexp(region, pathname, temp, tokens, token, ")", NULL);
    }
    if (string_equal(open, "[")) {
      return for_list_sexp(
        region,
        pathname,
        temp,
        tokens,
        token,
        "]",
        "@square-bracket"
      );
    }
    if (string_equal(open, "{")) {
      return for_list_sexp(
        region,
        pathname,
        temp,
        tokens,
        token,
        "}",
        "@curly-bracket"
      );
    }
    sexp_parse_error(pathname, span, "unexpected bracket start");
  }

  if (is_bracket_end_token(token)) {
    sexp_parse_error(pathname, span, "unexpected bracket end");
  }

  sexp_parse_error(pathname, span, "unexpected token");
}

sexp_document_t *parse_sexp_document(
  region_t *region,
  const char *pathname,
  struct position_t origin,
  const char *source
) {
  assert(region);
  assert(pathname);
  assert(source);

  char *pathname_copy = string_copy(region, pathname);
  region_t *temp = make_region();

  lexer_t *lexer = make_lexer(temp, source, ";", origin);
  list_t *tokens = lexer_lex(temp, lexer);

  array_t *forms = make_array(temp);
  while (true) {
    ignore_line_comments(tokens);
    if (list_is_empty(tokens)) break;

    token_t *first = list_first(tokens);
    sexp_t *form = for_sexp(
      region,
      pathname_copy,
      temp,
      tokens,
      token_span(first)
    );
    array_push(forms, form);
  }

  struct position_t end = lexer_position(lexer);

  sexp_document_t *document = region_alloc(region, sizeof(sexp_document_t));
  document->region = region;
  document->location = location_of(
    pathname_copy,
    (struct span_t) { .start = origin, .end = end }
  );
  document->forms = copy_elements(region, forms);
  document->length = array_length(forms);

  region_free(temp);
  return document;
}

region_t *sexp_document_region(const sexp_document_t *self) {
  assert(self);
  return self->region;
}

size_t sexp_document_length(const sexp_document_t *self) {
  assert(self);
  return self->length;
}

const sexp_t *sexp_document_get(const sexp_document_t *self, size_t index) {
  assert(self);
  assert(index < self->length);
  return self->forms[index];
}

struct source_location_t sexp_document_location(
  const sexp_document_t *self
) {
  assert(self);
  return self->location;
}

bool is_symbol_sexp(const sexp_t *self) {
  assert(self);
  return self->kind == SYMBOL_SEXP_KIND;
}

bool is_string_sexp(const sexp_t *self) {
  assert(self);
  return self->kind == STRING_SEXP_KIND;
}

bool is_int_sexp(const sexp_t *self) {
  assert(self);
  return self->kind == INT_SEXP_KIND;
}

bool is_float_sexp(const sexp_t *self) {
  assert(self);
  return self->kind == FLOAT_SEXP_KIND;
}

bool is_list_sexp(const sexp_t *self) {
  assert(self);
  return self->kind == LIST_SEXP_KIND;
}

const char *symbol_sexp_content(const sexp_t *self) {
  assert(is_symbol_sexp(self));
  return self->as.symbol;
}

const char *string_sexp_content(const sexp_t *self) {
  assert(is_string_sexp(self));
  return self->as.string;
}

int64_t int_sexp_content(const sexp_t *self) {
  assert(is_int_sexp(self));
  return self->as.int_value;
}

double float_sexp_content(const sexp_t *self) {
  assert(is_float_sexp(self));
  return self->as.float_value;
}

size_t list_sexp_length(const sexp_t *self) {
  assert(is_list_sexp(self));
  return self->as.list.length;
}

const sexp_t *list_sexp_get(const sexp_t *self, size_t index) {
  assert(is_list_sexp(self));
  assert(index < self->as.list.length);
  return self->as.list.elements[index];
}

struct source_location_t sexp_location(const sexp_t *self) {
  assert(self);
  return self->location;
}
