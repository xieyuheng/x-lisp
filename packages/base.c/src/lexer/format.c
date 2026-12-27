#include "index.h"

struct line_t {
  size_t index;
  char *content;
  size_t content_length;
  char *underline;
};

typedef struct line_t line_t;

static line_t *make_line(region_t *region, size_t index, char *content) {
  assert(region);
  assert(content);

  line_t *line = region_alloc(region, sizeof(line_t));
  line->index = index;
  line->content = content;
  line->content_length = utf8_string_length(content);
  line->underline = NULL;
  return line;
}

static char *make_underline(
  region_t *region,
  struct span_t span,
  const text_t *text,
  line_t *line,
  size_t start,
  size_t end
) {
  buffer_t *buffer = make_buffer(region);
  for (size_t i = start; i < end; i++) {
    char mark = (span.start.index <= i && i < span.end.index) ? '~' : ' ';
    // the position just past the end of the line is the newline or the end of file
    size_t width = (i - start < line->content_length)
      ? code_point_display_width(text_get_code_point(text, i))
      : 1;
    // a character occupies as many columns as its display width
    for (size_t column = 0; column < width; column++) {
      write_char(buffer, mark);
    }
  }

  char *underline = buffer_to_string(region, buffer);
  if (string_is_blank(underline)) {
    return NULL;
  }
  return underline;
}

static void lines_mark_underline(
  region_t *region,
  array_t *lines,
  struct span_t span,
  const text_t *text
) {
  size_t cursor = 0;
  for (size_t i = 0; i < array_length(lines); i++) {
    line_t *line = array_get(lines, i);
    size_t start = cursor;
    size_t end = cursor + line->content_length + 1;
    line->underline = make_underline(region, span, text, line, start, end);
    cursor = end;
  }
}

static bool line_is_close_to_span(line_t *line, struct span_t span) {
  size_t close_height = 3;
  return ((span.start.row < line->index + close_height) &&
      (line->index < span.end.row + close_height));
}

static size_t get_prefix_margin(array_t *lines) {
  size_t length = array_length(lines);
  size_t digit_count = 0;
  while (length > 0) {
    length = length / 10;
    digit_count++;
  }

  return digit_count + 1;
}

static void write_line_report(
  buffer_t *buffer,
  line_t *line,
  size_t prefix_margin
) {
  size_t line_count = line->index + 1;
  write_template(
    buffer,
    "%*ld | %s\n",
    (int) prefix_margin,
    (long) line_count,
    line->content
  );
  if (line->underline) {
    write_template(
      buffer,
      "%*s | %s\n",
      (int) prefix_margin,
      "",
      line->underline
    );
  }
}

void write_span_in_context(
  buffer_t *buffer,
  struct span_t span,
  const char *context
) {
  assert(buffer);
  assert(context);

  region_t *temp = make_region();

  size_t cursor = 0;
  size_t index = 0;
  char *content = string_next_line(temp, context, &cursor);
  array_t *lines = make_array(temp);
  while (content) {
    array_push(lines, make_line(temp, index, content));
    content = string_next_line(temp, context, &cursor);
    index++;
  }

  text_t *text = make_text(temp, context);
  lines_mark_underline(temp, lines, span, text);

  size_t prefix_margin = get_prefix_margin(lines);
  for (size_t i = 0; i < array_length(lines); i++) {
    line_t *line = array_get(lines, i);
    if (line_is_close_to_span(line, span)) {
      write_line_report(buffer, line, prefix_margin);
    }
  }

  region_free(temp);
}

static void write_position(
  buffer_t *buffer,
  struct position_t position
) {
  write_template(
    buffer,
    "%ld:%ld",
    (long) (position.row + 1),
    (long) (position.column + 1)
  );
}

void write_message_with_location(
  buffer_t *buffer,
  const char *message,
  struct source_location_t location
) {
  assert(buffer);
  assert(location.pathname);

  region_t *temp = make_region();

  path_t *path = make_path(temp, location.pathname);
  write_path_relative_to_cwd(buffer, path);
  write_string(buffer, ":");
  write_position(buffer, location.span.start);
  if (message) {
    write_string(buffer, " -- ");
    write_string(buffer, message);
  }

  write_newline(buffer);

  if (fs_is_file(location.pathname)) {
    char *context = fs_read(temp, location.pathname);
    write_span_in_context(buffer, location.span, context);
  }

  region_free(temp);
}
