---
title: buffer
---

# 概述

`buffer_t` 是 region 管理的可增长字节缓冲区。

- 不提供逐对象释放，buffer 及其扩容产生的历史分配都由 region 统一回收。
- `make_buffer` 创建未初始化 buffer。
- `make_zero_buffer` 创建零初始化 buffer，扩容时新增区域也保持为零。

# 数据模型

- `bytes`：底层字节数组。
- `cursor`：当前写入位置，同时也是逻辑长度 `buffer_length`。
- `capacity`：当前容量。
- `zero_on_grow`：扩容时是否将新增区域清零。

`buffer_raw_bytes` 返回当前内部字节数组。扩容后旧指针可能失效；旧字节数组仍留在 region 中，直到 region 回收。

# API 分层

## 原始字节操作

```c
buffer_get_byte
buffer_put_byte
buffer_put_bytes
buffer_append_byte
buffer_append_bytes
buffer_seek
buffer_clear
buffer_ensure_capacity
```

这些函数直接操作字节、cursor 和容量。

## 文本与格式化写入

```c
write_char
write_string
write_substring
write_template
write_int
write_uint
write_newline
```

这些函数在 buffer 当前 cursor 处写入文本或格式化结果，返回 `void`。

## 复制与转换

```c
buffer_copy
buffer_equal
buffer_to_string
```

`buffer_to_string(region, buffer)` 把当前逻辑内容复制为 region 中的 NUL 结尾字符串。

# cursor 与 seek

`buffer_length(buffer) == cursor`。

常规连续写入时，cursor 位于末尾，表现为追加。

`buffer_seek(buffer, n)` 直接把逻辑长度设为 `n`：

- `n < 当前长度`：逻辑上截断，后续写入从 `n` 开始，并覆盖物理上仍存在的旧字节；
- `n > 当前长度`：逻辑长度变大，新增区域是否清零取决于 `zero_on_grow`。

`buffer_put_byte(buffer, index, byte)` 写入指定下标；若 `index + 1 > cursor`，会把 cursor 推进到 `index + 1`。

# `write_` 命名说明

`write_*` 表示向调用方传入的 `buffer_t` 写入文本或格式化输出：

- 对应 C `write` / `fwrite` 的“从当前位置写入并推进位置”语义；
- `format_*` 保留给返回 `char *` 字符串的函数；
- 目标类型已经在第一个参数 `buffer_t *` 中明确，因此不会与文件 I/O 混淆；
- 原始字节追加使用 `buffer_append_byte` / `buffer_append_bytes`，文本写入使用 `write_*`。

# 示例

```c
region_t *region = make_region();

buffer_t *buffer = make_buffer(region);
write_string(buffer, "value = ");
write_int(buffer, 42);
write_newline(buffer);

char *text = buffer_to_string(region, buffer);
```
