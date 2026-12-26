#include "index.h"

int main(void) {
  region_t *region = make_region();

  assert(string_equal("abc", "abc"));
  assert(!string_equal("abc", "abd"));

  char *abc = string_copy(region, "abc");
  assert(string_equal("abc", abc));

  assert(string_equal("", string_empty(region)));
  assert(string_is_empty(""));
  assert(!string_is_empty("a"));
  assert(string_is_blank(""));
  assert(string_is_blank(" \t\n"));
  assert(!string_is_blank(" a "));

  assert(string_length("") == 0);
  assert(string_length("1") == 1);
  assert(string_length("12") == 2);
  assert(string_length("123") == 3);

  assert(string_hash_code("abc") == string_hash_code("abc"));
  assert(string_hash_code("abc") != string_hash_code("abd"));

  {
    assert(string_is_int_with_base("123", 10));
    assert(string_is_int_with_base("-123", 10));

    assert(!string_is_int_with_base("123", 3));
    assert(!string_is_int_with_base("-123", 3));
  }

  {
    assert(string_is_int("123"));
    assert(string_is_int("-123"));
    assert(string_is_int("+123"));
    assert(!string_is_int("a123"));
    assert(!string_is_int("123a"));

    assert(!string_is_int("0x123z"));
    assert(string_is_int("0x123a"));
    assert(string_is_int("0x123A"));
    assert(string_is_int("-0x123a"));
    assert(!string_is_int("--0x123A"));

    assert(string_is_int("0b10"));
    assert(!string_is_int("0o10"));
  }

  {
    assert(string_parse_int_with_base("", 10) == 0);
    assert(string_parse_int_with_base("-", 10) == 0);
    assert(string_parse_int_with_base("-1", 10) == -1);
    assert(string_parse_int_with_base("123", 10) == 123);
    assert(string_parse_int_with_base("+123", 10) == 123);
    assert(string_parse_int_with_base("-123", 10) == -123);

    assert(string_parse_int_with_base("10", 16) == 16);
    assert(string_parse_int_with_base("+10", 16) == 16);
    assert(string_parse_int_with_base("-10", 16) == -16);

    assert(string_parse_int_with_base("0x10", 16) == 16);
    assert(string_parse_int_with_base("+0x10", 16) == 16);
    assert(string_parse_int_with_base("-0x10", 16) == -16);

    assert(string_parse_int_with_base("010", 8) == 8);
    assert(string_parse_int_with_base("-010", 8) == -8);

    assert(string_parse_int_with_base("10", 8) == 8);
    assert(string_parse_int_with_base("-10", 8) == -8);

    assert(string_parse_int_with_base("10", 2) == 2);
    assert(string_parse_int_with_base("-10", 2) == -2);

    assert(string_parse_int_with_base("0b10", 2) == 2);
    assert(string_parse_int_with_base("-0b10", 2) == -2);
  }

  {
    assert(string_parse_int("") == 0);
    assert(string_parse_int("-") == 0);
    assert(string_parse_int("-1") == -1);
    assert(string_parse_int("123") == 123);
    assert(string_parse_int("+123") == 123);
    assert(string_parse_int("-123") == -123);

    assert(string_parse_int("0x10") == 16);
    assert(string_parse_int("+0x10") == 16);
    assert(string_parse_int("-0x10") == -16);

    assert(string_parse_int("010") == 8);
    assert(string_parse_int("-010") == -8);

    assert(string_parse_int("0b10") == 2);
    assert(string_parse_int("-0b10") == -2);
  }

  {
    assert(string_parse_uint_with_base("", 16) == 0);
    assert(string_parse_uint_with_base("f", 16) == 15);
    assert(string_parse_uint_with_base("F", 16) == 15);
    assert(string_parse_uint_with_base("ff", 16) == 255);
    assert(string_parse_uint_with_base("FF", 16) == 255);
    assert(string_parse_uint_with_base("FF:123", 16) == 255);
  }

  {
    assert(string_parse_uint("0x0") == 0);
    assert(string_parse_uint("0xf") == 15);
    assert(string_parse_uint("0xF") == 15);
    assert(string_parse_uint("0xff") == 255);
    assert(string_parse_uint("0xFF") == 255);
    assert(string_parse_uint("0xFF:123") == 255);
  }

  char *abc123 = string_append(region, "abc", "123");
  assert(string_equal(abc123, "abc123"));

  assert(string_starts_with(abc123, "abc"));
  assert(string_ends_with(abc123, "123"));

  assert(string_equal(string_substring(region, "01234", 2, 4), "23"));

  assert(string_find_char_index("01234", '0') == 0);
  assert(string_find_char_index("01234", '1') == 1);
  assert(string_find_char_index("01234", '2') == 2);
  assert(string_find_char_index("01234", '5') == -1);
  assert(string_find_char_index("", '5') == -1);
  assert(string_find_char_index("", '\0') == 0);

  assert(string_find_substring_index("01234", "0") == 0);
  assert(string_find_substring_index("01234", "1") == 1);
  assert(string_find_substring_index("01234", "2") == 2);
  assert(string_find_substring_index("01234", "5") == -1);

  assert(string_find_substring_index("01234", "01") == 0);
  assert(string_find_substring_index("01234", "12") == 1);
  assert(string_find_substring_index("01234", "23") == 2);
  assert(string_find_substring_index("01234", "21") == -1);

  assert(string_find_last_char_index("012340123401234", '0') == 10);
  assert(string_find_last_char_index("012340123401234", '1') == 11);
  assert(string_find_last_char_index("012340123401234", '2') == 12);
  assert(string_find_last_char_index("012340123401234", '5') == -1);

  assert(string_equal(string_trim_left(region, "  abc  "), "abc  "));
  assert(string_equal(string_trim_right(region, "  abc  "), "  abc"));
  assert(string_equal(string_trim_start(region, "  abc  "), "abc  "));
  assert(string_equal(string_trim_end(region, "  abc  "), "  abc"));
  assert(string_equal(string_trim(region, "  abc  "), "abc"));
  assert(string_equal(string_trim_start(region, "   "), ""));
  assert(string_equal(string_trim_end(region, "   "), ""));
  assert(string_equal(string_trim(region, "   "), ""));

  assert(string_count_char("0aaa0", 'b') == 0);
  assert(string_count_char("0aaa0", 'a') == 3);
  assert(string_count_char("0aaa0", '0') == 2);

  assert(!string_has_char("0aaa0", 'b'));
  assert(string_has_char("0aaa0", 'a'));
  assert(string_has_char("0aaa0", '0'));

  assert(string_count_substring("0aaa0", "a") == 3);
  assert(string_count_substring("0aaa0", "aa") == 2);
  assert(string_count_substring("0aaa0", "aaa") == 1);
  assert(string_count_substring("0aaa0aaa", "aa") == 4);
  assert(string_count_substring("0aaa0aaa", "aaa") == 2);

  assert(string_equal(string_to_lower_case(region, "ABC"), "abc"));
  assert(string_equal(string_to_upper_case(region, "abc"), "ABC"));

  assert(string_equal_mod_case("ABC", "abc"));
  assert(string_equal_mod_case("abc", "ABC"));
  assert(!string_equal_mod_case("abc", "abd"));

  {
    assert(string_is_double("0"));
    assert(string_is_double("0.1"));
    assert(string_is_double(".1"));
    assert(string_is_double("0.0"));

    assert(string_is_double("+0"));
    assert(string_is_double("+0.1"));
    assert(string_is_double("+.1"));
    assert(string_is_double("+0.0"));

    assert(string_is_double("-0"));
    assert(string_is_double("-0.1"));
    assert(string_is_double("-.1"));
    assert(string_is_double("-0.0"));
  }

  {
    assert(string_parse_double("0") == 0);
    assert(string_parse_double("0.1") == 0.1);
    assert(string_parse_double(".1") == 0.1);
    assert(string_parse_double("0.0") == 0);

    assert(string_parse_double("+0") == 0);
    assert(string_parse_double("+0.1") == 0.1);
    assert(string_parse_double("+.1") == 0.1);
    assert(string_parse_double("+0.0") == 0);

    assert(string_parse_double("-0") == 0);
    assert(string_parse_double("-0.1") == -0.1);
    assert(string_parse_double("-.1") == -0.1);
    assert(string_parse_double("-0.0") == 0);
  }

  {
    const char *string = "";
    size_t cursor = 0;
    assert(string_next_word(region, string, &cursor) == NULL);
    assert(string_next_word(region, string, &cursor) == NULL);
  }

  {
    const char *string = "  \n  \t  ";
    size_t cursor = 0;
    assert(string_next_word(region, string, &cursor) == NULL);
  }

  {
    const char *string = " abc 123 ";
    size_t cursor = 0;
    assert(string_equal(string_next_word(region, string, &cursor), "abc"));
    assert(string_equal(string_next_word(region, string, &cursor), "123"));
    assert(string_next_word(region, string, &cursor) == NULL);
  }

  {
    const char *string = " ab cd";
    size_t cursor = 0;
    assert(string_equal(string_next_word(region, string, &cursor), "ab"));
    assert(cursor == 4);
    assert(string_equal(string_next_word(region, string, &cursor), "cd"));
    assert(cursor == 6);
    assert(string_next_word(region, string, &cursor) == NULL);
  }

  {
    const char *string = "  abc";
    size_t cursor = 0;
    assert(string_equal(string_next_word(region, string, &cursor), "abc"));
    assert(cursor == 5);
    assert(string_next_word(region, string, &cursor) == NULL);
  }

  {
    const char *string =
      "123\n"
      "456\n"
      "789\n";
    size_t cursor = 0;
    assert(string_equal(string_next_line(region, string, &cursor), "123"));
    assert(string_equal(string_next_line(region, string, &cursor), "456"));
    assert(string_equal(string_next_line(region, string, &cursor), "789"));
    assert(string_next_line(region, string, &cursor) == NULL);
  }

  {
    const char *string =
      "123\n"
      "\n"
      "789\n";
    size_t cursor = 0;
    assert(string_equal(string_next_line(region, string, &cursor), "123"));
    assert(string_equal(string_next_line(region, string, &cursor), ""));
    assert(string_equal(string_next_line(region, string, &cursor), "789"));
    assert(string_next_line(region, string, &cursor) == NULL);
  }

  {
    const char *string =
      "123\n"
      "456\n"
      "789";
    size_t cursor = 0;
    assert(string_equal(string_next_line(region, string, &cursor), "123"));
    assert(string_equal(string_next_line(region, string, &cursor), "456"));
    assert(string_equal(string_next_line(region, string, &cursor), "789"));
    assert(string_next_line(region, string, &cursor) == NULL);
  }

  {
    const char *string =
      "123\n"
      "456\n"
      "789";
    size_t cursor = 0;
    assert(string_equal(string_next_split(region, string, "\n", &cursor), "123"));
    assert(string_equal(string_next_split(region, string, "\n", &cursor), "456"));
    assert(string_equal(string_next_split(region, string, "\n", &cursor), "789"));
    assert(string_next_split(region, string, "\n", &cursor) == NULL);
  }

  region_free(region);
  return 0;
}
