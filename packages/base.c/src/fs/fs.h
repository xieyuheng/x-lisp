#pragma once

// These follow symbolic links.
bool fs_exists(const char *pathname);
bool fs_is_file(const char *pathname);
bool fs_is_directory(const char *pathname);

// Check whether the last path component is a symbolic link without
// dereferencing it.
bool fs_is_symlink(const char *pathname);

char *fs_read(region_t *region, const char *pathname);
void fs_write(const char *pathname, const char *string);

void fs_ensure_directory(const char *pathname);
void fs_ensure_file(const char *pathname);

void fs_delete_file(const char *pathname);
void fs_delete_directory(const char *pathname);
void fs_delete(const char *pathname);

void fs_rename(const char *old_pathname, const char *new_pathname);
