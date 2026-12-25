#include "index.h"

static void partition(
  array_t *array, compare_fn_t *compare_fn,
  int64_t left, int64_t right,
  int64_t *less_pointer, int64_t *greater_pointer
) {
  void *pivot = array_get(array, (size_t) ((left + right) / 2));
  int64_t less = left;
  int64_t greater = right;
  int64_t i = left;
  while (i <= greater) {
    ordering_t ordering = compare_fn(array_get(array, (size_t) i), pivot);
    if (ordering < 0) {
      array_swap(array, (size_t) i, (size_t) less);
      less++;
      i++;
    } else if (ordering > 0) {
      array_swap(array, (size_t) i, (size_t) greater);
      greater--;
    } else {
      i++;
    }
  }

  *less_pointer = less - 1;
  *greater_pointer = greater + 1;
}

static void quicksort(
  array_t *array, compare_fn_t *compare_fn,
  int64_t left, int64_t right
) {
  if (left < right) {
    int64_t less, greater;
    partition(array, compare_fn, left, right, &less, &greater);
    quicksort(array, compare_fn, left, less);
    quicksort(array, compare_fn, greater, right);
  }
}

void array_sort(array_t *array, compare_fn_t *compare_fn) {
  assert(array);
  assert(compare_fn);

  size_t length = array_length(array);
  if (length < 2) return;
  quicksort(array, compare_fn, 0, (int64_t) length - 1);
}
