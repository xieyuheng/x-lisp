#include "index.h"

int main(void) {
  region_t *region = make_region();

  {
    fs_recursive_iter_t *iter = fs_make_recursive_iter(".");
    region_mark_t mark = region_mark(region);

    size_t count = 0;
    char *name = fs_recursive_iter_next(region, iter);
    while (name) {
      count++;
      region_rewind(region, mark);
      name = fs_recursive_iter_next(region, iter);
    }
    assert(count > 0);

    fs_recursive_iter_free(iter);
  }

  {
    fs_ensure_file("fs-recursive-iter-tmp/a.txt");
    fs_ensure_file("fs-recursive-iter-tmp/sub/b.txt");

    region_mark_t mark = region_mark(region);
    fs_recursive_iter_t *iter = fs_make_recursive_iter("fs-recursive-iter-tmp");

    bool saw_root_file = false;
    bool saw_sub = false;
    bool saw_sub_file = false;
    size_t count = 0;

    char *name = fs_recursive_iter_next(region, iter);
    while (name) {
      if (string_equal(name, "a.txt")) {
        saw_root_file = true;
      } else if (string_equal(name, "sub")) {
        saw_sub = true;
      } else if (string_equal(name, "sub/b.txt")) {
        saw_sub_file = true;
      } else {
        assert(false);
      }

      count++;
      region_rewind(region, mark);
      name = fs_recursive_iter_next(region, iter);
    }

    assert(count == 3);
    assert(saw_root_file);
    assert(saw_sub);
    assert(saw_sub_file);

    fs_recursive_iter_free(iter);
    region_rewind(region, mark);

    fs_delete_file("fs-recursive-iter-tmp/sub/b.txt");
    fs_delete_directory("fs-recursive-iter-tmp/sub");
    fs_delete_file("fs-recursive-iter-tmp/a.txt");
    fs_delete_directory("fs-recursive-iter-tmp");
  }

  region_free(region);
  return 0;
}
