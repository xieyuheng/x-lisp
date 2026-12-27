---
title: json
---

不透明的 JSON ADT 与解析器。

- `json_t` 表示一个 JSON 值。
- 一个 JSON 输入对应一个根 `json_t *`。
- JSON 是纯数据，不携带 source location，也没有 document 类型。
- 结构体不公开，只能通过谓词和访问器操作。

# 构造函数

可以在代码中直接构造 JSON 值，所有内存归 `region` 所有：

```c
json_t *make_null_json(region_t *region);
json_t *make_bool_json(region_t *region, bool value);
json_t *make_number_json(region_t *region, double value);
json_t *make_string_json(region_t *region, const char *content);

json_t *make_array_json(region_t *region);
void array_json_push(json_t *self, const json_t *element);
void array_json_put(json_t *self, size_t index, const json_t *element);

json_t *make_object_json(region_t *region);
void object_json_put(json_t *self, const char *key, const json_t *value);
```

示例：

```c
json_t *object = make_object_json(region);
object_json_put(object, "name", make_string_json(region, "json"));

json_t *array = make_array_json(region);
array_json_push(array, make_number_json(region, 1));
array_json_push(array, make_bool_json(region, true));
array_json_put(array, 0, make_number_json(region, 2));
object_json_put(object, "items", array);
```

`make_string_json` 和 `object_json_put` 都会把字符串复制到 `region`。

`array_json_put` 只替换已有元素，要求 `index < array_json_length(self)`。

# 语法

`parse_json` 解析恰好一个 JSON 值：

- 空输入是错误。
- 根值之后的尾随 token 是错误。
- JSON 不支持注释；lexer 的 line comment 配置为 `NULL`。
- 空白字符被忽略。
- 支持 `null`、`true`、`false`、number、string、array、object。

# Number

JSON number 语法比通用 lexer 的 int/float 规则更严格：

```text
json_number :=
  [ "-" ] ( "0" | [1-9][0-9]* )
  ( "." [0-9]+ )?
  ( [eE] [ "+" | "-" ]? [0-9]+ )?
```

解析器会按该语法再次验证 token content，拒绝：

```text
+1
01
-01
.5
1.
0x10
0b10
010
nan
inf
```

`number_json` 是唯一的数字 variant，内部统一保存为 `double`：

- 整数 token 会转换为 `double`。
- 浮点 token 也会解析为 `double`。
- 访问函数：`number_json_value`。

# String

字符串使用双引号。

字符串转义复用 lexer 当前支持的 JSON 子集：

```text
\n  \t  \b  \f  \r  \"  \\
```

不支持：

```text
\/      Unicode/斜杠转义
\uXXXX  Unicode 码点转义
```

未知转义是错误。

# Array 与 Object

- Array 元素按原顺序保存，使用 `array_json_length` 和 `array_json_get` 访问。
- Object key 必须是字符串。
- Object 保持 key 的首次插入顺序。
- 重复 key 时，后面的值覆盖前面的值，但 key 的位置保持首次插入位置。
- `object_json_get` 按 key 查找；不存在时返回 `NULL`。
- `object_json_key_at` / `object_json_value_at` 用于按下标遍历 object，顺序为插入顺序。

# 错误处理

JSON 语法错误会向 `stderr` 输出诊断并 `exit(1)`，包括：

- 空输入；
- 尾随 token；
- 非法 JSON number；
- 注释；
- 非字符串 object key；
- 错误的冒号或分隔符；
- 未闭合字符串或未知转义；
- 括号不匹配；
- 非法 symbol；
- 意外结束。

# 输出

公开的输出 API 只有：

```c
void write_json(buffer_t *buffer, const json_t *self);
```

它把完整 JSON 值写入调用方提供的 buffer，不分配 region 内存。

内部实现会处理：

- `null` / `true` / `false`；
- number：使用 `%.17g` 输出，`nan` / `inf` 视为错误；
- string：双引号包裹并转义 `"`、`\`、`\b`、`\f`、`\n`、`\r`、`\t`；
- array：`[1, 2, 3]`；
- object：按插入顺序输出，格式为 `{"x": 1, "y": 2}`。

字符串内容转义和完整字符串字面量写入都是 JSON 模块内部实现细节，不单独公开。

# 生命周期

- `parse_json` 的输出 region 拥有根节点、全部子节点、字符串、array 元素数组和 object 内部数据。
- 输入 `source` 只在 `parse_json` 调用期间借用，返回的 JSON 树不引用源码。
- lexer、token 和解析临时数组放在内部临时 region，解析返回前释放。
- JSON 树的生命周期由输出 region 管理。
