#pragma once

file_t *open_file_or_fail(const char *pathname, const char *mode);
void file_close(file_t *file);
int file_raw_fd(file_t *file);
int64_t file_size(file_t *file);

char *file_read_string(region_t *region, file_t *file);
uint8_t *file_read_bytes(region_t *region, file_t *file);
void file_write_bytes(file_t *file, const uint8_t *bytes, size_t size);
void file_write_string(file_t *file, const char *string);

void file_lock(file_t *file);
void file_unlock(file_t *file);

void buffer_read(buffer_t *self, file_t *file);
void buffer_write(const buffer_t *self, file_t *file);
