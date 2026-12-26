#include "index.h"

int main(void) {
  region_t *region = make_region();

  assert(fs_exists("."));
  assert(fs_is_directory("."));
  assert(!fs_is_file("."));

  char *content = fs_read(region, "src/file/abc.txt");
  assert(string_equal(
    content,
    "abc\n"
    "abc\n"
    "abc\n"
  ));

  fs_write("fs-test.tmp", "hello");
  assert(fs_exists("fs-test.tmp"));
  char *written = fs_read(region, "fs-test.tmp");
  assert(string_equal(written, "hello"));
  fs_delete_file("fs-test.tmp");
  assert(!fs_exists("fs-test.tmp"));

  fs_ensure_directory("fs-ensure-tmp/a");
  assert(fs_is_directory("fs-ensure-tmp/a"));
  fs_delete_directory("fs-ensure-tmp/a");
  fs_delete_directory("fs-ensure-tmp");

  fs_ensure_file("fs-ensure-tmp/file.txt");
  assert(fs_is_file("fs-ensure-tmp/file.txt"));
  fs_delete_file("fs-ensure-tmp/file.txt");
  fs_delete_directory("fs-ensure-tmp");

  region_free(region);
  return 0;
}
