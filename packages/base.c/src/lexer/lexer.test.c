#include "index.h"

static list_t *test_lex(region_t *region, const char *string) {
  region_t *lexer_region = make_region();
  struct position_t origin = { .index = 0, .row = 0, .column = 0 };
  lexer_t *lexer = make_lexer(lexer_region, string, "//", origin);
  list_t *tokens = lexer_lex(region, lexer);
  region_free(lexer_region);
  return tokens;
}

int main(void) {
  region_t *region = make_region();

  {
    list_t *tokens = test_lex(region, "");
    assert(list_length(tokens) == 0);
  }

  {
    list_t *tokens = test_lex(region, " ");
    assert(list_length(tokens) == 0);
  }

  {
    list_t *tokens = test_lex(region, " \n \t \n ");
    assert(list_length(tokens) == 0);
  }

  {
    list_t *tokens = test_lex(region, "abc");
    assert(list_length(tokens) == 1);

    const token_t *token = list_first(tokens);
    assert(token_is_symbol(token));
    assert(string_equal(token_content(token), "abc"));
    struct span_t span = token_span(token);
    assert(span.start.index == 0);
    assert(span.start.row == 0);
    assert(span.start.column == 0);
    assert(span.end.index == 3);
    assert(span.end.row == 0);
    assert(span.end.column == 3);
  }

  {
    list_t *tokens = test_lex(region, "()");
    assert(list_length(tokens) == 2);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_bracket_start(token));
      assert(string_equal(token_content(token), "("));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_bracket_end(token));
      assert(string_equal(token_content(token), ")"));
    }
  }

  {
    list_t *tokens = test_lex(region, "a b c");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "c"));
    }
  }

  {
    list_t *tokens = test_lex(region, "(a)");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_bracket_start(token));
      assert(string_equal(token_content(token), "("));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_bracket_end(token));
      assert(string_equal(token_content(token), ")"));
    }
  }

  {
    list_t *tokens = test_lex(region, ": #");
    assert(list_length(tokens) == 2);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), ":"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "#"));
    }
  }

  {
    list_t *tokens = test_lex(region, "1 0 -1");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_int(token));
      assert(string_equal(token_content(token), "1"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_int(token));
      assert(string_equal(token_content(token), "0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_int(token));
      assert(string_equal(token_content(token), "-1"));
    }
  }

  {
    list_t *tokens = test_lex(region, "1.0 0.0 -1.0");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_float(token));
      assert(string_equal(token_content(token), "1.0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_float(token));
      assert(string_equal(token_content(token), "0.0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_float(token));
      assert(string_equal(token_content(token), "-1.0"));
    }
  }

  {
    list_t *tokens = test_lex(region, "\"a\" \"b\" \"\\n\"");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_string(token));
      assert(string_equal(token_content(token), "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_string(token));
      assert(string_equal(token_content(token), "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_string(token));
      assert(string_equal(token_content(token), "\n"));
    }
  }

  {
    list_t *tokens = test_lex(region, "a b // comment\n c");
    assert(list_length(tokens) == 4);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_line_comment(token));
      assert(string_equal(token_content(token), "// comment"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "c"));
    }
  }

  {
    // space after line comment introducer is not required.
    list_t *tokens = test_lex(region, "a b //comment\n c");
    assert(list_length(tokens) == 4);

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_line_comment(token));
      assert(string_equal(token_content(token), "//comment"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token_is_symbol(token));
      assert(string_equal(token_content(token), "c"));
    }
  }

  {
    region_t *lexer_region = make_region();
    struct position_t origin = { .index = 10, .row = 2, .column = 3 };
    lexer_t *lexer = make_lexer(lexer_region, "ab", "//", origin);

    assert(lexer_position(lexer).index == 10);
    assert(lexer_position(lexer).row == 2);
    assert(lexer_position(lexer).column == 3);

    token_t *token = lexer_next_token(region, lexer);
    assert(token_is_symbol(token));
    assert(string_equal(token_content(token), "ab"));

    struct span_t span = token_span(token);
    assert(span.start.index == 10);
    assert(span.start.row == 2);
    assert(span.start.column == 3);
    assert(span.end.index == 12);
    assert(span.end.row == 2);
    assert(span.end.column == 5);

    assert(lexer_next_token(region, lexer) == NULL);
    region_free(lexer_region);
  }

  region_free(region);
  return 0;
}
