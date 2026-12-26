#include "index.h"

int main(void) {
  region_t *region = make_region();
  region_t *copy_region = make_region();

  {
    buffer_t *buffer = make_zero_buffer(region, 3);
    assert(buffer_length(buffer) == 3);
    assert(buffer_get_byte(buffer, 0) == 0);
    assert(buffer_get_byte(buffer, 1) == 0);
    assert(buffer_get_byte(buffer, 2) == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    buffer_put_byte(buffer, 0, 'a');
    buffer_put_byte(buffer, 1, 'b');
    buffer_put_byte(buffer, 2, 'c');
    assert(buffer_length(buffer) == 3);
    assert(buffer_get_byte(buffer, 0) == 'a');
    assert(buffer_get_byte(buffer, 1) == 'b');
    assert(buffer_get_byte(buffer, 2) == 'c');
  }

  {
    buffer_t *buffer = make_buffer(region);
    buffer_put_byte(buffer, 0, 'a');
    buffer_put_byte(buffer, 1, 'b');
    buffer_put_byte(buffer, 2, 'c');
    buffer_clear(buffer);
    assert(buffer_length(buffer) == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    buffer_append_string(buffer, "abc");

    buffer_t *copy = buffer_copy(copy_region, buffer);
    assert(buffer_region(copy) == copy_region);
    assert(buffer_equal(buffer, copy));
    assert(buffer_length(copy) == 3);
    assert(buffer_get_byte(copy, 0) == 'a');
    assert(buffer_get_byte(copy, 1) == 'b');
    assert(buffer_get_byte(copy, 2) == 'c');

    buffer_put_byte(buffer, 0, 'x');
    assert(!buffer_equal(buffer, copy));
  }

  {
    buffer_t *buffer = make_buffer(region);
    assert(strcmp(buffer_to_string(region, buffer), "") == 0);
    buffer_append_char(buffer, 'a');
    assert(strcmp(buffer_to_string(region, buffer), "a") == 0);
    buffer_append_char(buffer, 'b');
    assert(strcmp(buffer_to_string(region, buffer), "ab") == 0);
    buffer_append_char(buffer, 'c');
    assert(strcmp(buffer_to_string(region, buffer), "abc") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    buffer_append_string(buffer, "abc");
    buffer_append_string(buffer, "def");
    assert(strcmp(buffer_to_string(region, buffer), "abcdef") == 0);
    buffer_append_substring(buffer, "012345", 1, 4);
    assert(strcmp(buffer_to_string(region, buffer), "abcdef123") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    for (size_t i = 0; i < 1000; i++) {
      buffer_append_char(buffer, 'a');
    }
    assert(buffer_length(buffer) == 1000);
    assert(buffer_get_byte(buffer, 0) == 'a');
    assert(buffer_get_byte(buffer, 999) == 'a');
  }

  {
    buffer_t *buffer = make_zero_buffer(region, 4);
    assert(buffer_region(buffer) == region);
    buffer_seek(buffer, 300);
    for (size_t i = 0; i < 300; i++) {
      assert(buffer_get_byte(buffer, i) == 0);
    }

    buffer_t *copy = buffer_copy(copy_region, buffer);
    buffer_seek(copy, 400);
    for (size_t i = 0; i < 400; i++) {
      assert(buffer_get_byte(copy, i) == 0);
    }
  }

  region_free(copy_region);
  region_free(region);
  return 0;
}
