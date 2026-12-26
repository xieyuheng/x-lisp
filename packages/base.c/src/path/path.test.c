#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    path_t *path = make_path(region, "abc");
    assert(path_region(path) == region);
    assert(string_equal(path_raw_string(path), "abc"));
  }

  {
    path_t *path = make_path(region, "");
    assert(string_equal(path_raw_string(path), ""));
  }

  {
    path_t *path = make_path(region, "a:");
    assert(!path_is_absolute(path));
    assert(string_equal(path_raw_string(path), "a:"));
    path_join(path, "");
    assert(string_equal(path_raw_string(path), "a:"));
    path_join(path, "b");
    assert(string_equal(path_raw_string(path), "a:/b"));
  }

  {
    path_t *path = make_path(region, "a/b");
    path_join(path, "/");
    assert(string_equal(path_raw_string(path), "a/b"));
    path_join(path, "//");
    assert(path_is_absolute(path));
    assert(string_equal(path_raw_string(path), "//"));
  }

  {
    path_t *path = make_path(region, "a/b/c");
    assert(string_equal(path_raw_string(path), "a/b/c"));
  }

  {
    path_t *path = make_path(region, "/aa/bb/cc");
    assert(path_is_absolute(path));
    assert(string_equal(path_raw_string(path), "/aa/bb/cc"));
  }

  {
    path_t *path = make_path(region, "a/b/c");
    path_join(path, "d/e/f");
    assert(string_equal(path_raw_string(path), "a/b/c/d/e/f"));
  }

  {
    path_t *path = make_path(region, "a/b/c");
    path_join(path, "/d/e/f");
    assert(string_equal(path_raw_string(path), "a/b/c/d/e/f"));
  }

  {
    path_t *path = make_path(region, "/a/b/c");
    path_join(path, "/d/e/f");
    assert(string_equal(path_raw_string(path), "/a/b/c/d/e/f"));
  }

  {
    path_t *path = make_path(region, "/a/b/c");
    path_join(path, "../../d/e/f");
    assert(string_equal(path_raw_string(path), "/a/d/e/f"));
  }

  {
    path_t *x = make_path(region, "/a/b/c");
    path_t *y = make_path(region, "/a/b/c/d/../d/../");
    assert(path_equal(x, y));
  }

  {
    path_t *x = make_path(region, "../a/..");
    path_t *y = make_path(region, "..");
    assert(path_equal(x, y));
  }

  {
    path_t *x = make_path(region, "../a/../../b/..");
    path_t *y = make_path(region, "../..");
    assert(path_equal(x, y));
  }

  {
    path_t *x = make_path(region, "/a/b/c");
    path_t *y = make_path(region, "////a/////b/////c/////");
    assert(path_equal(x, y));
  }

  {
    path_t *x = make_path(region, "/a/b/c");
    path_t *y = make_path(region, "/./././a/./././////b/././././c/././");
    assert(path_equal(x, y));
  }

  {
    path_t *x = make_path(region, "/a/b/c");
    path_t *y = make_path(region, "/a/b/d");
    path_t *z = path_relative(region, x, y);
    path_t *w = make_path(region, "../d");
    assert(path_equal(z, w));
    assert(string_equal(path_copy_string(region, z), "../d"));
  }

  {
    path_t *x = make_path(region, "/a/b/c");
    path_t *y = make_path(region, "/a/b");
    path_t *z = path_relative(region, x, y);
    path_t *w = make_path(region, "..");
    assert(path_equal(z, w));
  }

  {
    path_t *x = make_path(region, "/a/b");
    path_t *y = make_path(region, "/a/b/c");
    path_t *z = path_relative(region, x, y);
    path_t *w = make_path(region, "c");
    assert(path_equal(z, w));
  }

  {
    region_t *temp_region = make_region();
    path_t *path = make_path(region, "a");
    char *segment = string_copy(temp_region, "b");
    path_push_segment(path, segment);
    region_free(temp_region);
    assert(string_equal(path_raw_string(path), "a/b"));
    assert(string_equal(path_get_segment(path, 1), "b"));
  }

  {
    path_t *path = make_path(region, "a/b");
    path_join_extension(path, ".txt");
    assert(string_equal(path_raw_string(path), "a/b.txt"));
  }

  {
    buffer_t *buffer = make_buffer(region);
    path_t *from = make_path(region, "/a/b/c");
    path_t *to = make_path(region, "/a/b/d");
    write_path_relative_to(buffer, from, to);
    assert(string_equal(buffer_to_string(region, buffer), "../d"));
  }

  {
    path_t *path = make_path(region, "");
    for (size_t i = 0; i < 100; i++) {
      path_join(path, "abcdefgh");
    }
    assert(path_segment_length(path) == 100);
    assert(string_length(path_raw_string(path)) == 100 * 8 + 99);

    path_pop_segment(path);
    assert(path_segment_length(path) == 99);
    assert(string_length(path_raw_string(path)) == 99 * 8 + 98);

    path_push_segment(path, "tail");
    assert(path_segment_length(path) == 100);
    assert(string_equal(path_get_segment(path, 99), "tail"));
    assert(string_length(path_raw_string(path)) == 99 * 8 + 4 + 99);
  }

  region_free(region);
  return 0;
}
