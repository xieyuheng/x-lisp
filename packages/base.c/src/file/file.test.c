#include "index.h"

int main(void) {
  region_t *region = make_region();

  char *base = string_copy(region, __FILE__);
  int last_separator = -1;
  for (int i = 0; base[i] != '\0'; i++) {
    if (base[i] == '/' || base[i] == '\\') last_separator = i;
  }
  if (last_separator != -1) base[last_separator] = '\0';

  char *pathname = string_append(region, base, "/abc.txt");

  {
    file_t *file = open_file_or_fail(pathname, "rb");
    char *content = file_read_string(region, file);
    assert(string_equal(
      content,
      "abc\n"
      "abc\n"
      "abc\n"
    ));
    file_close(file);
  }

  {
    file_t *file = open_file_or_fail(pathname, "rb");
    buffer_t *buffer = make_buffer(region);
    buffer_read(buffer, file);
    file_close(file);

    assert(buffer_length(buffer) == 12);
    char *content = buffer_to_string(region, buffer);
    assert(string_equal(
      content,
      "abc\n"
      "abc\n"
      "abc\n"
    ));
  }

  region_free(region);
  return 0;
}
