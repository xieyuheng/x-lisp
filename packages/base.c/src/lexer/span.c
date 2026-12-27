#include "index.h"

struct position_t zero_position(void) {
  return (struct position_t) {
    .index = 0,
    .row = 0,
    .column = 0,
  };
}

struct position_t position_forward_char(struct position_t position, char c) {
  position.index++;

  if (c == '\n') {
    position.column = 0;
    position.row++;
  } else {
    position.column++;
  }

  return position;
}

struct span_t span_union(struct span_t x, struct span_t y) {
  return (struct span_t) {
    .start = x.start.index < y.start.index ? x.start : y.start,
    .end = x.end.index > y.end.index ? x.end : y.end,
  };
}
