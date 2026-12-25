#pragma once

void memory_clear(void *pointer, size_t size);
void memory_copy(void *dest, const void *src, size_t n);
void memory_copy_reverse(void *dest, const void *src, size_t n);
bool memory_is_little_endian(void);

#define memory_store(dest, x) memory_copy(dest, &x, sizeof x)
#define memory_load(dest, x) memory_copy(&x, dest, sizeof x)
