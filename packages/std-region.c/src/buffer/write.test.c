#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    buffer_t *buffer = make_buffer(region);
    write_template(buffer, "abc");
    write_template(buffer, "def");
    assert(strcmp(buffer_to_string(region, buffer), "abcdef") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    write_template(buffer, "%s", "");
    write_template(buffer, "%s", "");
    assert(strcmp(buffer_to_string(region, buffer), "") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    write_template(buffer, " (%s) ", "abc");
    assert(strcmp(buffer_to_string(region, buffer), " (abc) ") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    write_uint(buffer, 1);
    write_uint(buffer, 2);
    write_uint(buffer, 3);
    assert(strcmp(buffer_to_string(region, buffer), "123") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    write_int(buffer, -1);
    write_int(buffer, -2);
    write_int(buffer, -3);
    assert(strcmp(buffer_to_string(region, buffer), "-1-2-3") == 0);
  }

  {
    buffer_t *buffer = make_buffer(region);
    write_string(buffer, "abc");
    write_string(buffer, "def");
    write_newline(buffer);
    assert(strcmp(buffer_to_string(region, buffer), "abcdef\n") == 0);
  }

  region_free(region);
  return 0;
}
