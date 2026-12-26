#include "index.h"

#include <direct.h>
#include <fcntl.h>
#include <io.h>
#include <sys/stat.h>

#define OS_WIN_PATH_CAPACITY 32768
#define OS_WIN_MODE_CAPACITY 16

static bool os_utf8_to_utf16(
  const char *string,
  wchar_t *wide,
  int capacity
) {
  if (!string) return false;

  int size = MultiByteToWideChar(
    CP_UTF8, MB_ERR_INVALID_CHARS, string, -1, wide, capacity
  );
  if (size > 0) return true;

  size = MultiByteToWideChar(CP_ACP, 0, string, -1, wide, capacity);
  return size > 0;
}

static char *os_utf16_to_utf8(region_t *region, const wchar_t *wide) {
  assert(region);
  if (!wide) return NULL;

  int size = WideCharToMultiByte(
    CP_UTF8, 0, wide, -1, NULL, 0, NULL, NULL
  );
  if (size <= 0) return NULL;

  char *string = region_alloc(region, (size_t) size);
  WideCharToMultiByte(CP_UTF8, 0, wide, -1, string, size, NULL, NULL);
  return string;
}

char *os_getcwd(region_t *region) {
  assert(region);

  DWORD size = GetCurrentDirectoryW(0, NULL);
  if (size == 0) return NULL;

  wchar_t *buffer = region_alloc(region, (size_t) size * sizeof(wchar_t));
  DWORD written = GetCurrentDirectoryW(size, buffer);
  if (written == 0 || written >= size) return NULL;

  return os_utf16_to_utf8(region, buffer);
}

FILE *os_fopen(const char *pathname, const char *mode) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  wchar_t wide_mode[OS_WIN_MODE_CAPACITY];

  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return NULL;
  }
  if (!os_utf8_to_utf16(mode, wide_mode, OS_WIN_MODE_CAPACITY)) {
    return NULL;
  }

  return _wfopen(wide_pathname, wide_mode);
}

int os_file_descriptor(FILE *file) {
  return _fileno(file);
}

int64_t os_file_size(FILE *file) {
  struct _stat64 st;
  if (_fstat64(_fileno(file), &st) != 0) return -1;
  return (int64_t) st.st_size;
}

bool os_file_sync(FILE *file) {
  return _commit(_fileno(file)) == 0;
}

void os_file_lock(FILE *file) {
  _lock_file(file);
}

void os_file_unlock(FILE *file) {
  _unlock_file(file);
}

int os_open_output_truncate(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return -1;
  }

  return _wopen(
    wide_pathname,
    _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY,
    _S_IREAD | _S_IWRITE
  );
}

int os_dup(int fd) {
  return _dup(fd);
}

int os_dup2(int old_fd, int new_fd) {
  return _dup2(old_fd, new_fd);
}

int os_close(int fd) {
  return _close(fd);
}

bool os_path_exists(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  DWORD attributes = GetFileAttributesW(wide_pathname);
  return attributes != INVALID_FILE_ATTRIBUTES;
}

bool os_path_is_file(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  DWORD attributes = GetFileAttributesW(wide_pathname);
  if (attributes == INVALID_FILE_ATTRIBUTES) return false;
  return (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

bool os_path_is_directory(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  DWORD attributes = GetFileAttributesW(wide_pathname);
  if (attributes == INVALID_FILE_ATTRIBUTES) return false;
  return (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

bool os_path_is_symlink(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  WIN32_FIND_DATAW data;
  HANDLE handle = FindFirstFileW(wide_pathname, &data);
  if (handle == INVALID_HANDLE_VALUE) return false;
  FindClose(handle);

  if ((data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0) {
    return false;
  }
  return data.dwReserved0 == IO_REPARSE_TAG_SYMLINK;
}

bool os_make_directory(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  return CreateDirectoryW(wide_pathname, NULL) != 0;
}

bool os_delete_file(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  return DeleteFileW(wide_pathname) != 0;
}

bool os_delete_directory(const char *pathname) {
  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return false;
  }

  return RemoveDirectoryW(wide_pathname) != 0;
}

bool os_delete(const char *pathname) {
  if (os_delete_file(pathname)) return true;
  return os_delete_directory(pathname);
}

bool os_rename(const char *old_pathname, const char *new_pathname) {
  wchar_t wide_old_pathname[OS_WIN_PATH_CAPACITY];
  wchar_t wide_new_pathname[OS_WIN_PATH_CAPACITY];

  if (!os_utf8_to_utf16(
    old_pathname, wide_old_pathname, OS_WIN_PATH_CAPACITY
  )) {
    return false;
  }
  if (!os_utf8_to_utf16(
    new_pathname, wide_new_pathname, OS_WIN_PATH_CAPACITY
  )) {
    return false;
  }

  return MoveFileExW(
    wide_old_pathname,
    wide_new_pathname,
    MOVEFILE_REPLACE_EXISTING
  ) != 0;
}

struct os_dir_t {
  HANDLE handle;
  WIN32_FIND_DATAW data;
  bool first;
};

os_dir_t *os_dir_open(const char *pathname) {
  assert(pathname);

  wchar_t wide_pathname[OS_WIN_PATH_CAPACITY];
  if (!os_utf8_to_utf16(pathname, wide_pathname, OS_WIN_PATH_CAPACITY)) {
    return NULL;
  }

  size_t length = wcslen(wide_pathname);
  bool need_separator = length > 0 &&
    wide_pathname[length - 1] != L'/' &&
    wide_pathname[length - 1] != L'\\';

  size_t pattern_capacity = length + (need_separator ? 1 : 0) + 2;
  wchar_t *pattern = malloc(pattern_capacity * sizeof(wchar_t));
  if (!pattern) return NULL;

  wcscpy(pattern, wide_pathname);
  if (need_separator) wcscat(pattern, L"\\");
  wcscat(pattern, L"*");

  os_dir_t *self = malloc(sizeof(os_dir_t));
  if (!self) {
    free(pattern);
    return NULL;
  }

  self->handle = FindFirstFileW(pattern, &self->data);
  self->first = true;
  free(pattern);

  if (self->handle == INVALID_HANDLE_VALUE) {
    free(self);
    return NULL;
  }

  return self;
}

char *os_dir_next(region_t *region, os_dir_t *self) {
  assert(region);
  assert(self);

  for (;;) {
    if (self->first) {
      self->first = false;
    } else if (!FindNextFileW(self->handle, &self->data)) {
      return NULL;
    }

    if (wcscmp(self->data.cFileName, L".") == 0) continue;
    if (wcscmp(self->data.cFileName, L"..") == 0) continue;

    return os_utf16_to_utf8(region, self->data.cFileName);
  }
}

void os_dir_close(os_dir_t *self) {
  if (!self) return;
  if (self->handle != INVALID_HANDLE_VALUE) {
    FindClose(self->handle);
    self->handle = INVALID_HANDLE_VALUE;
  }
  free(self);
}

uint64_t os_monotonic_nanoseconds(void) {
  LARGE_INTEGER frequency;
  LARGE_INTEGER counter;
  QueryPerformanceFrequency(&frequency);
  QueryPerformanceCounter(&counter);

  uint64_t seconds = (uint64_t) (counter.QuadPart / frequency.QuadPart);
  uint64_t remainder = (uint64_t) (counter.QuadPart % frequency.QuadPart);
  return seconds * 1000000000ULL +
    (remainder * 1000000000ULL) / (uint64_t) frequency.QuadPart;
}

void os_sleep_nanoseconds(uint64_t nanoseconds) {
  if (nanoseconds == 0) {
    SwitchToThread();
    return;
  }

  if (nanoseconds >= 1000000ULL) {
    Sleep((DWORD) ((nanoseconds + 999999ULL) / 1000000ULL));
  } else {
    SwitchToThread();
  }
}
