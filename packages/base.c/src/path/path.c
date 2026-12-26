#include "index.h"

struct path_t {
  region_t *region;
  array_t *segment_stack;
  buffer_t *buffer;
  char *root;
  bool is_absolute;
};

static void path_update_string(path_t *self);
static void path_push_segment_owned(path_t *self, char *segment);
static void path_execute(path_t *self, const char *segment);

static char *path_normalize_separators(region_t *region, const char *string) {
  assert(region);
  assert(string);

  char *result = string_copy(region, string);
  for (size_t i = 0; result[i] != '\0'; i++) {
    if (result[i] == '\\') result[i] = '/';
  }
  return result;
}

static void path_clear(path_t *self) {
  assert(self);
  array_clear(self->segment_stack);
  self->is_absolute = false;
}

static size_t path_unc_root_length(const char *string) {
  const char *p = string + 2;
  const char *server_end = p;
  while (*server_end != '\0' && *server_end != '/') server_end++;
  if (*server_end != '/') return 2;

  const char *share = server_end + 1;
  const char *share_end = share;
  while (*share_end != '\0' && *share_end != '/') share_end++;
  return (size_t) (share_end - string);
}

static void path_assign(path_t *self, const char *string) {
  assert(self);
  assert(string);

  region_t *temp = make_region();
  char *normalized = path_normalize_separators(temp, string);
  path_clear(self);

  const char *cursor = normalized;
  size_t length = string_length(normalized);

  if (length >= 3 &&
      isalpha((unsigned char) normalized[0]) &&
      normalized[1] == ':' &&
      normalized[2] == '/') {
    self->is_absolute = true;
    self->root = string_substring(self->region, normalized, 0, 2);
    cursor = normalized + 3;
  } else if (length >= 2 &&
             normalized[0] == '/' &&
             normalized[1] == '/' &&
             (length < 3 || normalized[2] != '/')) {
    self->is_absolute = true;
    size_t root_length = path_unc_root_length(normalized);
    self->root = string_substring(self->region, normalized, 0, root_length);
    cursor = normalized + root_length;
  } else if (length >= 1 && normalized[0] == '/') {
    self->is_absolute = true;
    self->root = string_copy(self->region, "");
    cursor = normalized + 1;
  } else {
    self->is_absolute = false;
    self->root = string_copy(self->region, "");
    cursor = normalized;
  }

  while (*cursor != '\0') {
    while (*cursor == '/') cursor++;
    if (*cursor == '\0') break;

    const char *end = cursor;
    while (*end != '\0' && *end != '/') end++;

    char *segment = string_substring(
      temp,
      normalized,
      (size_t) (cursor - normalized),
      (size_t) (end - normalized)
    );
    path_execute(self, segment);
    cursor = end;
  }

  path_update_string(self);
  region_free(temp);
}

path_t *make_path(region_t *region, const char *string) {
  assert(region);
  assert(string);

  path_t *self = region_alloc(region, sizeof(path_t));
  self->region = region;
  self->segment_stack = make_array(region);
  self->buffer = make_buffer(region);
  self->root = string_copy(region, "");
  self->is_absolute = false;
  path_assign(self, string);
  return self;
}

region_t *path_region(const path_t *self) {
  assert(self);
  return self->region;
}

char *path_copy_string(region_t *region, const path_t *self) {
  assert(region);
  assert(self);
  return string_copy(region, path_raw_string(self));
}

path_t *make_cwd_path(region_t *region) {
  assert(region);
  char *cwd = os_getcwd(region);
  assert(cwd);
  return make_path(region, cwd);
}

bool path_is_relative(const path_t *self) {
  assert(self);
  return !self->is_absolute;
}

bool path_is_absolute(const path_t *self) {
  assert(self);
  return self->is_absolute;
}

path_t *path_copy(region_t *region, const path_t *self) {
  assert(region);
  assert(self);
  return make_path(region, path_raw_string(self));
}

bool path_equal(const path_t *x, const path_t *y) {
  assert(x);
  assert(y);
  return string_equal(path_raw_string(x), path_raw_string(y));
}

static void path_update_string(path_t *self) {
  assert(self);

  buffer_t *buffer = self->buffer;
  buffer_clear(buffer);

  size_t segment_count = array_length(self->segment_stack);

  if (path_is_absolute(self)) {
    if (self->root[0] != '\0') {
      buffer_append_string(buffer, self->root);
      if (segment_count > 0 || string_ends_with(self->root, ":")) {
        buffer_append_char(buffer, '/');
      }
    } else {
      buffer_append_char(buffer, '/');
    }
  }

  for (size_t i = 0; i < segment_count; i++) {
    if (i > 0) {
      buffer_append_char(buffer, '/');
    }
    buffer_append_string(buffer, array_get(self->segment_stack, i));
  }

  buffer_append_char(buffer, '\0');
}

static void path_execute(path_t *self, const char *segment) {
  assert(self);
  assert(segment);

  if (string_is_empty(segment)) {
    return;
  }

  if (string_equal(segment, ".")) {
    return;
  }

  if (string_equal(segment, "..")) {
    if (array_is_empty(self->segment_stack) ||
        string_equal(array_top(self->segment_stack), "..")) {
      array_push(self->segment_stack, string_copy(self->region, segment));
    } else {
      array_pop(self->segment_stack);
    }
    return;
  }

  array_push(self->segment_stack, string_copy(self->region, segment));
}

static bool path_string_is_absolute_drive_or_unc(const char *string) {
  size_t length = string_length(string);

  if (length >= 3 &&
      isalpha((unsigned char) string[0]) &&
      string[1] == ':' &&
      (string[2] == '/' || string[2] == '\\')) {
    return true;
  }

  if (length >= 2 &&
      string[0] == '/' &&
      string[1] == '/' &&
      (length < 3 || string[2] != '/')) {
    return true;
  }

  if (length >= 2 &&
      string[0] == '\\' &&
      string[1] == '\\' &&
      (length < 3 || string[2] != '\\')) {
    return true;
  }

  return false;
}

void path_join(path_t *self, const char *string) {
  assert(self);
  assert(string);

  if (path_string_is_absolute_drive_or_unc(string)) {
    path_assign(self, string);
    return;
  }

  region_t *temp = make_region();
  char *normalized = path_normalize_separators(temp, string);
  const char *cursor = normalized;

  while (*cursor != '\0') {
    while (*cursor == '/') cursor++;
    if (*cursor == '\0') break;

    const char *end = cursor;
    while (*end != '\0' && *end != '/') end++;

    char *segment = string_substring(
      temp,
      normalized,
      (size_t) (cursor - normalized),
      (size_t) (end - normalized)
    );
    path_execute(self, segment);
    cursor = end;
  }

  path_update_string(self);
  region_free(temp);
}

void path_join_extension(path_t *self, const char *extension) {
  assert(self);
  assert(extension);

  char *segment = path_pop_segment(self);
  char *new_segment = string_append(self->region, segment, extension);
  path_push_segment_owned(self, new_segment);
}

const char *path_raw_string(const path_t *self) {
  assert(self);
  assert(self->buffer);
  return (const char *) buffer_raw_bytes(self->buffer);
}

void write_path(buffer_t *buffer, const path_t *self) {
  write_string(buffer, path_raw_string(self));
}

size_t path_segment_length(const path_t *self) {
  assert(self);
  return array_length(self->segment_stack);
}

const char *path_top_segment(const path_t *self) {
  assert(self);
  return array_top(self->segment_stack);
}

const char *path_get_segment(const path_t *self, size_t index) {
  assert(self);
  return array_get(self->segment_stack, index);
}

char *path_pop_segment(path_t *self) {
  assert(self);
  char *segment = array_pop(self->segment_stack);
  path_update_string(self);
  return segment;
}

static void path_push_segment_owned(path_t *self, char *segment) {
  assert(self);
  assert(segment);

  array_push(self->segment_stack, segment);
  path_update_string(self);
}

void path_push_segment(path_t *self, const char *segment) {
  assert(self);
  assert(segment);

  path_push_segment_owned(self, string_copy(self->region, segment));
}

static size_t find_relative_index(const path_t *from, const path_t *to) {
  for (size_t i = 0; i < array_length(from->segment_stack); i++) {
    if (i >= array_length(to->segment_stack)) {
      return i;
    }

    char *from_segment = array_get(from->segment_stack, i);
    char *to_segment = array_get(to->segment_stack, i);

    if (!string_equal(from_segment, to_segment)) {
      return i;
    }
  }

  return array_length(from->segment_stack);
}

path_t *path_relative(
  region_t *region,
  const path_t *from,
  const path_t *to
) {
  assert(region);
  assert(from);
  assert(to);

  if (!((path_is_relative(from) && path_is_relative(to)) ||
        (path_is_absolute(from) && path_is_absolute(to)))) {
    fprintf(stderr, "from and to must be both absolute or both relative\n");
    fprintf(stderr, "  from: %s\n", path_raw_string(from));
    fprintf(stderr, "  to: %s\n", path_raw_string(to));
    exit(1);
  }

  const char *from_root = from->root ? from->root : "";
  const char *to_root = to->root ? to->root : "";
  bool roots_match = string_equal(from_root, to_root) ||
    from_root[0] == '\0' ||
    to_root[0] == '\0';
  if (!roots_match) {
    fprintf(stderr, "from and to must have the same root\n");
    fprintf(stderr, "  from: %s\n", path_raw_string(from));
    fprintf(stderr, "  to: %s\n", path_raw_string(to));
    exit(1);
  }

  size_t relative_index = find_relative_index(from, to);
  size_t from_length = array_length(from->segment_stack);
  size_t to_length = array_length(to->segment_stack);

  path_t *relative_path = make_path(region, "");

  for (size_t i = 0; i < from_length - relative_index; i++) {
    array_push(relative_path->segment_stack, string_copy(region, ".."));
  }

  for (size_t i = 0; i < to_length - relative_index; i++) {
    size_t segment_index = relative_index + i;
    char *to_segment = array_get(to->segment_stack, segment_index);
    array_push(relative_path->segment_stack, string_copy(region, to_segment));
  }

  path_update_string(relative_path);
  return relative_path;
}

void write_path_relative_to(
  buffer_t *buffer,
  const path_t *from,
  const path_t *to
) {
  assert(buffer);

  region_t *temp = make_region();
  path_t *relative_path = path_relative(temp, from, to);
  write_template(buffer, "%s", path_raw_string(relative_path));
  region_free(temp);
}

void write_path_relative_to_cwd(buffer_t *buffer, const path_t *to) {
  assert(buffer);

  region_t *temp = make_region();
  path_t *cwd_path = make_cwd_path(temp);
  path_t *relative_path = path_relative(temp, cwd_path, to);
  write_template(buffer, "%s", path_raw_string(relative_path));
  region_free(temp);
}
