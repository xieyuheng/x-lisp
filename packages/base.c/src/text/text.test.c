#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    text_t *text = make_text(region, "abc");
    assert(text_region(text) == region);
    assert(text_length(text) == 3);
    assert(text_get_code_point(text, 0) == 0x61);
    assert(text_get_code_point(text, 1) == 0x62);
    assert(text_get_code_point(text, 2) == 0x63);
  }

  {
    text_t *text = make_text(region, "中文");
    assert(text_length(text) == 2);
    assert(text_get_code_point(text, 0) == 0x4e2d);
    assert(text_get_code_point(text, 1) == 0x6587);
  }

  assert(text_equal(make_text(region, "中文"), make_text(region, "中文")));
  assert(!text_equal(make_text(region, "中文"), make_text(region, "中")));
  assert(text_equal(make_text(region, "abc"), make_text(region, "abc")));
  assert(!text_equal(make_text(region, "abc"), make_text(region, "abd")));

  {
    text_t *text = make_text(region, "中文");
    text_t *copy = text_copy(region, text);
    assert(copy != text);
    assert(text_equal(copy, text));
    assert(string_equal(text_string(copy), "中文"));
  }

  assert(text_equal(
    make_text(region, "中文abc"),
    text_append(region, make_text(region, "中文"), make_text(region, "abc"))
  ));

  {
    text_t *text = make_text(region, "中文");
    assert(text_equal(text_subtext(region, text, 0, 1), make_text(region, "中")));
    assert(text_equal(text_subtext(region, text, 1, 2), make_text(region, "文")));
  }

  assert(string_equal(text_string(make_text(region, "中文")), "中文"));
  assert(string_equal(text_string(make_text(region, "abc")), "abc"));
  assert(string_equal(text_string(make_text(region, "")), ""));

  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "0")) == 0);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "1")) == 1);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "2")) == 2);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "5")) == -1);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "01")) == 0);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "12")) == 1);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "23")) == 2);
  assert(text_find_subtext_index(make_text(region, "01234"), make_text(region, "21")) == -1);

  {
    text_t *text = make_text(region, "ab");
    text_t *longer = make_text(region, "abc");
    text_t *empty = make_text(region, "");
    assert(text_find_subtext_index(text, longer) == -1);
    assert(text_find_subtext_index(text, empty) == 0);
    assert(text_find_subtext_index(empty, empty) == 0);
    assert(text_find_subtext_index(empty, text) == -1);
  }

  region_free(region);
  return 0;
}
