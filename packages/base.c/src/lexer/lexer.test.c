#include "index.h"

static list_t *test_lex(region_t *region, const char *string) {
  region_t *lexer_region = make_region();
  lexer_t *lexer = make_lexer(lexer_region, string);
  lexer->line_comment_introducer = "//";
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
    list_t *tokens = test_lex(region, "()");
    assert(list_length(tokens) == 2);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == BRACKET_START_TOKEN);
      assert(string_equal(token->content, "("));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == BRACKET_END_TOKEN);
      assert(string_equal(token->content, ")"));
    }
  }

  {
    list_t *tokens = test_lex(region, "a b c");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "c"));
    }
  }

  {
    list_t *tokens = test_lex(region, "(a)");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == BRACKET_START_TOKEN);
      assert(string_equal(token->content, "("));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == BRACKET_END_TOKEN);
      assert(string_equal(token->content, ")"));
    }
  }

  {
    list_t *tokens = test_lex(region, ": #");
    assert(list_length(tokens) == 2);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, ":"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "#"));
    }
  }

  {
    list_t *tokens = test_lex(region, "1 0 -1");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == INT_TOKEN);
      assert(string_equal(token->content, "1"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == INT_TOKEN);
      assert(string_equal(token->content, "0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == INT_TOKEN);
      assert(string_equal(token->content, "-1"));
    }
  }

  {
    list_t *tokens = test_lex(region, "1.0 0.0 -1.0");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == FLOAT_TOKEN);
      assert(string_equal(token->content, "1.0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == FLOAT_TOKEN);
      assert(string_equal(token->content, "0.0"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == FLOAT_TOKEN);
      assert(string_equal(token->content, "-1.0"));
    }
  }

  {
    list_t *tokens = test_lex(region, "\"a\" \"b\" \"\\n\"");
    assert(list_length(tokens) == 3);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == STRING_TOKEN);
      assert(string_equal(token->content, "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == STRING_TOKEN);
      assert(string_equal(token->content, "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == STRING_TOKEN);
      assert(string_equal(token->content, "\n"));
    }
  }

  {
    list_t *tokens = test_lex(region, "a b // comment\n c");
    assert(list_length(tokens) == 4);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == LINE_COMMENT_TOKEN);
      assert(string_equal(token->content, "// comment"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "c"));
    }
  }

  {
    // space after line comment introducer is not required.
    list_t *tokens = test_lex(region, "a b //comment\n c");
    assert(list_length(tokens) == 4);

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "a"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "b"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == LINE_COMMENT_TOKEN);
      assert(string_equal(token->content, "//comment"));
    }

    {
      token_t *token = list_pop_front(tokens);
      assert(token->kind == SYMBOL_TOKEN);
      assert(string_equal(token->content, "c"));
    }
  }

  region_free(region);
  return 0;
}
