---
title: buffer
---

# 关于 `write_` 前缀与 cursor / seek 行为

`write_` 表示“向调用方传入的 `buffer_t` 写入格式化输出”，返回 void。
它对应 C 的 `write` / `fwrite` 语义：从 buffer 当前 cursor 开始写入，
写完推进 cursor；并不保证写到 buffer 末尾。

`buffer_t` 的 cursor 同时也是它的逻辑长度（`buffer_length`）。
`buffer_seek` 可以把 cursor 移到任意位置：
  - 向后 seek：buffer 逻辑长度变小，后续 `write_*` 会从该位置覆盖旧字节；
  - 向前 seek：buffer 逻辑长度变大，后续 `write_*` 从新位置继续写入。

因此本模块不把这类函数命名为 `append_*`，因为 seek 后并非总是追加。
若要保持普通追加行为，应让 cursor 始终位于当前末尾（常规连续写入即如此）。
