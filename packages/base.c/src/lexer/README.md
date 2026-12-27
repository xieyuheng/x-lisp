---
title: lexer
---

不透明的 lexer/token ADT，负责把源码切分为 token，并记录源码位置。

- `lexer_t`、`token_t` 的结构体不公开。
- token 类型通过 `is_*_token` 谓词判断。
- `token_content` 和 `token_span` 是各 token variant 共享的访问器。

# 生命周期

`make_lexer` 和 `lexer_lex` / `lexer_next_token` 可以接收不同的 region：

- **lexer region**：由 `make_lexer` 接收，拥有 `lexer_t` 和 lexing 过程中的中间分配。
- **output region**：由 `lexer_lex` / `lexer_next_token` 接收，只接收 token list、`token_t` 和最终 `token_content`。
- **输入字符串**：借用，必须在 lexing 期间保持有效。
- **line comment introducer**：借用配置字符串，可以为 `NULL`。

典型用法：

```c
region_t *lexer_region = make_region();
region_t *output_region = make_region();

lexer_t *lexer = make_lexer(lexer_region, source, "//", zero_position());
list_t *tokens = lexer_lex(output_region, lexer);

// 输出已产生，lexer region 可以立即回收
region_free(lexer_region);

// 继续使用 output_region 中的 tokens
// ...

region_free(output_region);
```

# Word 切分

一个 word 是连续的非空白、非 mark 字符。

- 空白字符：空格、制表、换行、垂直制表、换页、回车。
- mark 字符：`'`、`` ` ``、`,`、`(`、`)`、`[`、`]`、`{`、`}`。
- `-`、`+`、`.`、`:`、`/`、`#` 都不是分隔符，属于 word 内部字符。

因此下面是完整的单个 word：

```text
2-torus
3-sphere
3f2c1
foo-bar
:x
#a
a/b
```

# 注释与字符串

- 当当前 word 以 `line_comment_introducer` 开头时，从该处到行尾视为行注释。
- 如果注释开头字符出现在 word 内部，它属于 symbol 内容。
- 在 sexp parser 中，line comment introducer 为 `;`。
- 双引号字符串由 lexer 解码常见反斜杠转义；未知转义和未闭合字符串都是错误。
- 空白被忽略，不产生 token。

# int / float / symbol 分类

每个非特殊 word 按以下顺序整体匹配：

```text
int → float → symbol
```

必须完整匹配整个 word，不能只匹配前缀。

## int

沿用 C 风格整数规则：

- 可选 `+` 或 `-`
- 十进制整数
- `0x` / `0X` 十六进制
- `0b` / `0B` 二进制
- 前导 `0` 的八进制，例如 `010` 解析为 `8`

## float

float 必须是十进制浮点字面量，且至少包含小数点或指数：

```text
[sign] (
    digits "." digits? exponent?
  | "." digits exponent?
  | digits exponent
)

exponent := [eE] [sign]? digits
```

例如：

```text
1.0
-1.0
.5
1.
1e3
-2.5e+2
1.e2
```

以下内容不是 float：

```text
nan
inf
infinity
0x1p2
08
09
1e
1.2.3
```

float 判定由 `lexer_word_is_float` 严格完成，不直接使用 libc `strtod` 的宽松语法。

## symbol

不满足 int 和 float 的 word 都是 symbol。

因此 `2-torus` 的判定过程是：

```text
word = "2-torus"
int   -> false
float -> false
symbol
```

`2-torus` 最终是 symbol，内容保持为 `"2-torus"`。

## 边界例子

| word | 结果 |
| --- | --- |
| `42` | int `42` |
| `-1` | int `-1` |
| `+1` | int `1` |
| `0b101` | int `5` |
| `0xFF` | int `255` |
| `010` | int `8` |
| `3.14` | float `3.14` |
| `-2.5e+2` | float `-250.0` |
| `1e3` | float `1000.0` |
| `.5` | float `0.5` |
| `1.` | float `1.0` |
| `2-torus` | symbol |
| `3-sphere` | symbol |
| `3f2c1` | symbol |
| `123abc` | symbol |
| `1+2` | symbol |
| `1:2` | symbol |
| `1/2` | symbol |
| `1.2.3` | symbol |
| `0xZZ` | symbol |
| `0b102` | symbol |
| `1e` | symbol |
| `08`、`09` | symbol |
| `nan`、`inf`、`infinity` | symbol |
| `-`、`+`、`.` | symbol |
| `:x`、`#a` | symbol |

# Token API

Token variant 使用谓词判断：

```c
bool is_symbol_token(const token_t *self);
bool is_string_token(const token_t *self);
bool is_int_token(const token_t *self);
bool is_float_token(const token_t *self);
bool is_bracket_start_token(const token_t *self);
bool is_bracket_end_token(const token_t *self);
bool is_quotation_mark_token(const token_t *self);
bool is_line_comment_token(const token_t *self);
```

所有 token 共享：

```c
const char *token_content(const token_t *self);
struct span_t token_span(const token_t *self);
```

`token_span` 使用字符索引，而不是字节索引。
