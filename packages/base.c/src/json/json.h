#pragma once

// 解析恰好一个 JSON 值。
//
// - `region` 拥有返回的整个 JSON 树及所有字符串、数组和对象数据。
// - `source` 只在本次调用期间借用。
// - JSON 不支持注释；空输入或尾随 token 都是错误。
json_t *parse_json(region_t *region, const char *source);

// 向 `buffer` 写入一个完整 JSON 值。
// 不分配 region 内存；字符串转义规则与 JSON 子集一致。
void write_json(buffer_t *buffer, const json_t *self);

// 构造函数：创建 JSON 值，内存归 `region` 所有。
json_t *make_null_json(region_t *region);
json_t *make_bool_json(region_t *region, bool value);
json_t *make_number_json(region_t *region, double value);
json_t *make_string_json(region_t *region, const char *content);

// 创建空 array，并通过 array_json_push 追加元素。
json_t *make_array_json(region_t *region);
void array_json_push(json_t *self, const json_t *element);

// 替换已有元素；要求 index < array_json_length(self)。
void array_json_put(json_t *self, size_t index, const json_t *element);

// 创建空 object，并通过 object_json_put 设置 key/value。
json_t *make_object_json(region_t *region);
void object_json_put(json_t *self, const char *key, const json_t *value);

bool is_null_json(const json_t *self);
bool is_bool_json(const json_t *self);
bool is_number_json(const json_t *self);
bool is_string_json(const json_t *self);
bool is_array_json(const json_t *self);
bool is_object_json(const json_t *self);

bool bool_json_value(const json_t *self);
double number_json_value(const json_t *self);
const char *string_json_content(const json_t *self);

size_t array_json_length(const json_t *self);
const json_t *array_json_get(const json_t *self, size_t index);

size_t object_json_length(const json_t *self);
const json_t *object_json_get(const json_t *self, const char *key);

// 按下标遍历 object，顺序为 key 的首次插入顺序。
// `index` 必须满足 `index < object_json_length(self)`。
const char *object_json_key_at(const json_t *self, size_t index);
const json_t *object_json_value_at(const json_t *self, size_t index);
