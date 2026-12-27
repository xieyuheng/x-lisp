#include "index.h"

static sexp_document_t *parse(region_t *region, const char *source) {
  return parse_sexp_document(region, "test.meta", zero_position(), source);
}

int main(void) {
  region_t *region = make_region();

  {
    sexp_document_t *document = parse(region, "");
    assert(sexp_document_region(document) == region);
    assert(sexp_document_length(document) == 0);

    struct source_location_t location = sexp_document_location(document);
    assert(string_equal(location.pathname, "test.meta"));
    assert(location.span.start.index == 0);
    assert(location.span.end.index == 0);
  }

  {
    sexp_document_t *document = parse(region, " \n ; comment\n \t");
    assert(sexp_document_length(document) == 0);
  }

  {
    sexp_document_t *document = parse(
      region,
      "abc 123 -2 3.5 \"hi\\n\""
    );
    assert(sexp_document_length(document) == 5);

    const sexp_t *symbol = sexp_document_get(document, 0);
    assert(is_symbol_sexp(symbol));
    assert(string_equal(symbol_sexp_content(symbol), "abc"));
    struct source_location_t location = sexp_location(symbol);
    assert(string_equal(location.pathname, "test.meta"));
    assert(location.span.start.index == 0);
    assert(location.span.end.index == 3);

    const sexp_t *integer = sexp_document_get(document, 1);
    assert(is_int_sexp(integer));
    assert(int_sexp_content(integer) == 123);

    const sexp_t *negative = sexp_document_get(document, 2);
    assert(is_int_sexp(negative));
    assert(int_sexp_content(negative) == -2);

    const sexp_t *floating = sexp_document_get(document, 3);
    assert(is_float_sexp(floating));
    assert(float_sexp_content(floating) == 3.5);

    const sexp_t *string = sexp_document_get(document, 4);
    assert(is_string_sexp(string));
    assert(string_equal(string_sexp_content(string), "hi\n"));
  }

  {
    sexp_document_t *document = parse(region, "(a (b) c)");
    assert(sexp_document_length(document) == 1);

    const sexp_t *list = sexp_document_get(document, 0);
    assert(is_list_sexp(list));
    assert(list_sexp_length(list) == 3);
    assert(is_symbol_sexp(list_sexp_get(list, 0)));
    assert(string_equal(symbol_sexp_content(list_sexp_get(list, 0)), "a"));

    const sexp_t *inner = list_sexp_get(list, 1);
    assert(is_list_sexp(inner));
    assert(list_sexp_length(inner) == 1);
    assert(string_equal(symbol_sexp_content(list_sexp_get(inner, 0)), "b"));

    assert(string_equal(symbol_sexp_content(list_sexp_get(list, 2)), "c"));

    struct source_location_t location = sexp_location(list);
    assert(location.span.start.index == 0);
    assert(location.span.end.index == 9);
    assert(sexp_location(inner).span.start.index == 3);
    assert(sexp_location(inner).span.end.index == 6);
  }

  {
    sexp_document_t *document = parse(region, "[a b] {:x 1}");
    assert(sexp_document_length(document) == 2);

    const sexp_t *square = sexp_document_get(document, 0);
    assert(is_list_sexp(square));
    assert(list_sexp_length(square) == 3);
    assert(is_symbol_sexp(list_sexp_get(square, 0)));
    assert(string_equal(
      symbol_sexp_content(list_sexp_get(square, 0)),
      "@square-bracket"
    ));
    assert(string_equal(symbol_sexp_content(list_sexp_get(square, 1)), "a"));
    assert(string_equal(symbol_sexp_content(list_sexp_get(square, 2)), "b"));

    const sexp_t *curly = sexp_document_get(document, 1);
    assert(is_list_sexp(curly));
    assert(list_sexp_length(curly) == 3);
    assert(string_equal(
      symbol_sexp_content(list_sexp_get(curly, 0)),
      "@curly-bracket"
    ));
    assert(string_equal(symbol_sexp_content(list_sexp_get(curly, 1)), ":x"));
    assert(is_int_sexp(list_sexp_get(curly, 2)));
    assert(int_sexp_content(list_sexp_get(curly, 2)) == 1);
  }

  {
    sexp_document_t *document = parse(region, "'(a b)");
    assert(sexp_document_length(document) == 1);

    const sexp_t *quoted = sexp_document_get(document, 0);
    assert(is_list_sexp(quoted));
    assert(list_sexp_length(quoted) == 2);
    assert(string_equal(
      symbol_sexp_content(list_sexp_get(quoted, 0)),
      "@quote"
    ));

    const sexp_t *operand = list_sexp_get(quoted, 1);
    assert(is_list_sexp(operand));
    assert(list_sexp_length(operand) == 2);
    assert(string_equal(symbol_sexp_content(list_sexp_get(operand, 0)), "a"));
    assert(string_equal(symbol_sexp_content(list_sexp_get(operand, 1)), "b"));

    assert(sexp_location(quoted).span.start.index == 0);
    assert(sexp_location(quoted).span.end.index == 6);
    assert(sexp_location(list_sexp_get(quoted, 0)).span.start.index == 0);
    assert(sexp_location(list_sexp_get(quoted, 0)).span.end.index == 1);
  }

  {
    sexp_document_t *document = parse(region, "(a ; comment\n b)");
    assert(sexp_document_length(document) == 1);

    const sexp_t *list = sexp_document_get(document, 0);
    assert(list_sexp_length(list) == 2);
    assert(string_equal(symbol_sexp_content(list_sexp_get(list, 0)), "a"));
    assert(string_equal(symbol_sexp_content(list_sexp_get(list, 1)), "b"));
  }

  {
    sexp_document_t *document = parse(
      region,
      "2-torus 3-sphere 3f2c1 42 -7 0b101 0xFF 010 3.14 1e3 .5 08 nan inf 1e 1.2.3 123abc 1+2 1:2 1/2"
    );
    assert(sexp_document_length(document) == 20);

    assert(is_symbol_sexp(sexp_document_get(document, 0)));
    assert(string_equal(
      symbol_sexp_content(sexp_document_get(document, 0)),
      "2-torus"
    ));
    assert(sexp_location(sexp_document_get(document, 0)).span.start.index == 0);
    assert(sexp_location(sexp_document_get(document, 0)).span.end.index == 7);

    assert(is_symbol_sexp(sexp_document_get(document, 1)));
    assert(string_equal(
      symbol_sexp_content(sexp_document_get(document, 1)),
      "3-sphere"
    ));
    assert(is_symbol_sexp(sexp_document_get(document, 2)));
    assert(string_equal(
      symbol_sexp_content(sexp_document_get(document, 2)),
      "3f2c1"
    ));

    assert(is_int_sexp(sexp_document_get(document, 3)));
    assert(int_sexp_content(sexp_document_get(document, 3)) == 42);
    assert(is_int_sexp(sexp_document_get(document, 4)));
    assert(int_sexp_content(sexp_document_get(document, 4)) == -7);
    assert(is_int_sexp(sexp_document_get(document, 5)));
    assert(int_sexp_content(sexp_document_get(document, 5)) == 5);
    assert(is_int_sexp(sexp_document_get(document, 6)));
    assert(int_sexp_content(sexp_document_get(document, 6)) == 255);
    assert(is_int_sexp(sexp_document_get(document, 7)));
    assert(int_sexp_content(sexp_document_get(document, 7)) == 8);

    assert(is_float_sexp(sexp_document_get(document, 8)));
    assert(float_sexp_content(sexp_document_get(document, 8)) == 3.14);
    assert(is_float_sexp(sexp_document_get(document, 9)));
    assert(float_sexp_content(sexp_document_get(document, 9)) == 1000.0);
    assert(is_float_sexp(sexp_document_get(document, 10)));
    assert(float_sexp_content(sexp_document_get(document, 10)) == 0.5);

    for (size_t i = 11; i < 20; i++) {
      const sexp_t *form = sexp_document_get(document, i);
      assert(is_symbol_sexp(form));
    }
  }

  {
    struct position_t origin = { .index = 10, .row = 2, .column = 3 };
    sexp_document_t *document = parse_sexp_document(
      region,
      "origin.meta",
      origin,
      "x"
    );

    struct source_location_t location = sexp_document_location(document);
    assert(string_equal(location.pathname, "origin.meta"));
    assert(location.span.start.index == 10);
    assert(location.span.start.row == 2);
    assert(location.span.start.column == 3);
    assert(location.span.end.index == 11);
    assert(location.span.end.row == 2);
    assert(location.span.end.column == 4);

    const sexp_t *form = sexp_document_get(document, 0);
    struct source_location_t form_location = sexp_location(form);
    assert(string_equal(form_location.pathname, "origin.meta"));
    assert(form_location.span.start.index == 10);
    assert(form_location.span.end.index == 11);
  }

  region_free(region);
  return 0;
}
