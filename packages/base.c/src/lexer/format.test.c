#include "index.h"

static char *report_of(
  region_t *region,
  const char *context,
  struct span_t span
) {
  buffer_t *buffer = make_buffer(region);
  write_span_in_context(buffer, span, context);
  return buffer_to_string(region, buffer);
}

static void assert_report(
  region_t *region,
  const char *context,
  struct span_t span,
  const char *expected
) {
  char *report = report_of(region, context, span);
  if (!string_equal(report, expected)) {
    fprintf(stderr, "expected:\n%sactual:\n%s\n", expected, report);
  }

  assert(string_equal(report, expected));
}

int main(void) {
  region_t *region = make_region();

  {
    // ascii -- one column per byte
    const char *context = "(define (f x) (not-found x))\n";
    struct span_t span = {
      .start = {.index = 15, .row = 0, .column = 15},
      .end = {.index = 24, .row = 0, .column = 24},
    };
    assert_report(region, context, span,
      " 1 | (define (f x) (not-found x))\n"
      "   |                ~~~~~~~~~     \n");
  }

  {
    // cjk -- one character per two columns
    // "(定义 不存在)": '(' 定 义 ' ' 不 存 在 ')' are characters 0..7
    const char *context = "(定义 不存在)\n";
    struct span_t span = {
      .start = {.index = 4, .row = 0, .column = 4},
      .end = {.index = 7, .row = 0, .column = 7},
    };
    assert_report(region, context, span,
      " 1 | (定义 不存在)\n"
      "   |       ~~~~~~  \n");
  }

  {
    // a character outside the basic plane is one character in two code units
    // "(定义 😀)": '(' 定 义 ' ' 😀 ')' are characters 0..5
    const char *context = "(定义 😀)\n";
    struct span_t span = {
      .start = {.index = 4, .row = 0, .column = 4},
      .end = {.index = 5, .row = 0, .column = 5},
    };
    assert_report(region, context, span,
      " 1 | (定义 😀)\n"
      "   |       ~~  \n");
  }

  region_free(region);
  return 0;
}
