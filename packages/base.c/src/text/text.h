#pragma once

text_t *make_text_take(region_t *region, char *string);
text_t *make_text(region_t *region, const char *string);
region_t *text_region(const text_t *self);

size_t text_length(const text_t *self);
char *text_string(const text_t *self);

code_point_t text_get_code_point(const text_t *self, size_t index);
bool text_equal(const text_t *left, const text_t *right);
text_t *text_copy(region_t *region, const text_t *self);
text_t *text_append(region_t *region, const text_t *left, const text_t *right);
text_t *text_subtext(region_t *region, const text_t *self, size_t start, size_t end);

int text_find_subtext_index(const text_t *self, const text_t *subtext);
