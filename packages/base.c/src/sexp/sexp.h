#pragma once

// 带源码位置的 s-expression ADT 与解析器。
//
// 语法、word 切分、int/float/symbol 分类、归一化、位置和所有权规则
// 详见同目录 README.md。
//
// 解析 source 中全部顶层 form 为 document：
// - `region` 拥有 document、sexp 节点、字符串、元素数组和 pathname 副本。
// - `source` 只在本次调用期间借用。
// - `origin` 是 source 首字符在完整文件中的位置。
sexp_document_t *parse_sexp_document(
  region_t *region,
  const char *pathname,
  struct position_t origin,
  const char *source
);

region_t *sexp_document_region(const sexp_document_t *self);
size_t sexp_document_length(const sexp_document_t *self);
const sexp_t *sexp_document_get(const sexp_document_t *self, size_t index);
struct source_location_t sexp_document_location(const sexp_document_t *self);

bool is_symbol_sexp(const sexp_t *self);
bool is_string_sexp(const sexp_t *self);
bool is_int_sexp(const sexp_t *self);
bool is_float_sexp(const sexp_t *self);
bool is_list_sexp(const sexp_t *self);

const char *symbol_sexp_content(const sexp_t *self);
const char *string_sexp_content(const sexp_t *self);
int64_t int_sexp_content(const sexp_t *self);
double float_sexp_content(const sexp_t *self);

size_t list_sexp_length(const sexp_t *self);
const sexp_t *list_sexp_get(const sexp_t *self, size_t index);

struct source_location_t sexp_location(const sexp_t *self);
