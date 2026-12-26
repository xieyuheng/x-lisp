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

  region_free(region);
  return 0;
}
