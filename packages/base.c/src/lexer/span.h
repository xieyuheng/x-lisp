#pragma once

struct position_t {
  size_t index;
  size_t row;
  size_t column;
};

struct position_t zero_position(void);
struct position_t position_forward_char(struct position_t position, char c);

struct span_t {
  struct position_t start;
  struct position_t end;
};

struct span_t span_union(struct span_t x, struct span_t y);

struct source_location_t {
  const char *pathname;
  struct span_t span;
};
