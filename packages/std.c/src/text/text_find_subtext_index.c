#include "index.h"

static bool match_from(const text_t *self, const text_t *subtext, size_t i) {
  for (size_t j = 0; j < text_length(subtext); j++) {
    if (text_get_code_point(self, i + j) != text_get_code_point(subtext, j)) {
      return false;
    }
  }

  return true;
}

int text_find_subtext_index(const text_t *self, const text_t *subtext) {
  size_t self_length = text_length(self);
  size_t subtext_length = text_length(subtext);

  if (subtext_length == 0) return 0;
  if (subtext_length > self_length) return -1;

  for (size_t i = 0; i <= self_length - subtext_length; i++) {
    if (match_from(self, subtext, i)) {
      return (int) i;
    }
  }

  return -1;
}
