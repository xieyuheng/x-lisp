# base.c

基于 region-based 内存管理的 C 基础库。

## 模块

| 模块 | 职责 |
| --- | --- |
| [region](src/region/README.md) | 基于区域的内存分配 |
| `control` | `unreachable` 等控制辅助 |
| `memory` | 内存清零、复制与字节序辅助 |
| `char` | ASCII 字符判定与十六进制转换 |
| `string` | C 字符串复制、查找、裁剪与解析 |
| `array` | 基于循环缓冲区的可增长数组 |
| `list` | 双向链表及迭代器 |
| `hash` | 保持插入顺序的哈希表 |
| `set` | 哈希集合 |
| `record` | 以字符串为 key 的 record |
| [buffer](src/buffer/README.md) | 可增长字节缓冲区及格式化写入 |
| `int` | 整数比较、对齐与字符串转换 |
| `utf8` | UTF-8 编解码、迭代与显示宽度 |
| `text` | 解码后的 UTF-8 文本 |
| `os` | POSIX/Windows 平台封装 |
| `path` | 路径解析、拼接与相对路径计算 |
| `file` | 文件读写、加锁与 stdout 重定向 |
| `fs` | 文件系统查询、删除、重命名与目录遍历 |
| `time` | 单调时钟与 sleep |
| `random` | 随机整数与浮点数 |
| [lexer](src/lexer/README.md) | 不透明 lexer/token、位置与词法消费 |
| [sexp](src/sexp/README.md) | 带源码位置的 s-expression ADT 与解析器 |
| [json](src/json/README.md) | JSON ADT 与解析器 |
