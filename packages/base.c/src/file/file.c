#include "index.h"

file_t *open_file_or_fail(const char *pathname, const char *mode) {
  file_t *file = os_fopen(pathname, mode);
  if (!file) {
    fprintf(stderr, "file name: %s\n", pathname);
    fprintf(stderr, "mode: %s\n", mode);
    exit(1);
  }

  setbuf(file, NULL);
  return file;
}

void file_close(file_t *file) {
  assert(file);
  assert(fclose(file) == 0);
}

int file_raw_fd(file_t *file) {
  assert(file);
  return os_file_descriptor(file);
}

int64_t file_size(file_t *file) {
  assert(file);
  int64_t size = os_file_size(file);
  assert(size >= 0);
  return size;
}

char *file_read_string(region_t *region, file_t *file) {
  assert(region);
  assert(file);

  int64_t size = file_size(file);
  char *string = region_alloc(region, (size_t) size + 1);
  size_t nbytes = fread(string, 1, (size_t) size, file);
  assert(nbytes == (size_t) size);
  string[size] = '\0';
  return string;
}

uint8_t *file_read_bytes(region_t *region, file_t *file) {
  assert(region);
  assert(file);

  int64_t size = file_size(file);
  size_t capacity = size > 0 ? (size_t) size : 1;
  uint8_t *bytes = region_alloc(region, capacity);
  size_t nbytes = fread(bytes, 1, (size_t) size, file);
  assert(nbytes == (size_t) size);
  return bytes;
}

void file_write_bytes(file_t *file, const uint8_t *bytes, size_t size) {
  assert(file);

  size_t offset = 0;
  while (offset < size) {
    size_t written = fwrite(bytes + offset, 1, size - offset, file);
    if (written == 0) break;
    offset += written;
  }

  if (offset != size) {
    if (file == stdout || file == stderr) {
      clearerr(file);
      return;
    }
    assert(offset == size);
  }
}

void file_write_string(file_t *file, const char *string) {
  assert(file);
  assert(string);

  file_write_bytes(file, (const uint8_t *) string, string_length(string));
  fflush(file);
  assert(os_file_sync(file));
}

void file_lock(file_t *file) {
  assert(file);
  os_file_lock(file);
}

void file_unlock(file_t *file) {
  assert(file);
  os_file_unlock(file);
}

void buffer_read(buffer_t *self, file_t *file) {
  assert(self);
  assert(file);

  int64_t size = file_size(file);
  size_t length = (size_t) size;

  buffer_ensure_capacity(self, length);
  if (length > 0) {
    size_t nbytes = fread(buffer_raw_bytes(self), 1, length, file);
    assert(nbytes == length);
  }
  buffer_seek(self, length);
}

void buffer_write(const buffer_t *self, file_t *file) {
  assert(self);
  assert(file);
  file_write_bytes(file, buffer_raw_bytes(self), buffer_length(self));
}
