---
title: sexp
---

带源码位置的 s-expression ADT 与解析器。

- `sexp_t` 表示单个带源码位置的 s-expression。
- `sexp_document_t` 表示一次解析得到的全部顶层 form。
- 所有结构体都不透明，只能通过公开接口函数操作。

# 词法

word 切分、行注释、字符串转义以及 int / float / symbol 的分类边界由 lexer 定义，详见 [lexer](../lexer/README.md)。

sexp parser 基于 lexer 产出的 token 流解析，并把 token 归一化为以下 sexp：

- `symbol` → `symbol_sexp`
- `string` → `string_sexp`
- `int` → `int_sexp`
- `float` → `float_sexp`
- `list` → `list_sexp`

# 语法与归一化

空白和行注释由 lexer 忽略，不会产生 sexp 节点。

语法归一化规则：

| 输入 | 归一化结果 |
| --- | --- |
| `(...)` | 普通 list |
| `[...]` | list，首元素为合成 symbol `@square-bracket` |
| `{...}` | list，首元素为合成 symbol `@curly-bracket` |
| `'x` | `(@quote x)` |
| `` `x `` | `(@quasiquote x)` |
| `,x` | `(@unquote x)` |
| `()` | 空 list |

# Location

每个 sexp 都带 `source_location_t`：

- `pathname` 是解析时复制到输出 region 的路径字符串。
- `span` 使用字符索引，而不是字节索引。

Span 约定：

- 原子节点覆盖其 token。
- list 覆盖开放括号到关闭括号。
- `[...]`、`{...}` 的合成头 symbol 覆盖开放括号。
- quote 归一化后的 list 覆盖从引号到 operand 结束；合成头 symbol 覆盖引号本身。
- document 的 span 从 `origin` 到解析结束位置。

# 错误处理

lexer 或 parser 遇到语法错误时，会向 `stderr` 输出带 pathname、行号和列号的诊断，然后 `exit(1)`。

parser 错误包括：

- 括号不匹配；
- 意外的关闭括号；
- 引号后缺少 operand；
- 输入提前结束。

lexer 级错误包括未闭合字符串、未知转义等，详见 [lexer](../lexer/README.md)。

# 生命周期

- `parse_sexp_document` 的输出 region 拥有 document、全部 sexp 节点、字符串、元素数组和 pathname 副本。
- 输入 `source` 仅在解析期间借用，返回的 AST 不引用源码。
- lexer 与 token 等解析中间数据放在内部临时 region，解析返回前释放。
- 访问器返回的指针在 region 存活期间有效，并且不可修改。
