# sexp

位于 [base.c] 的 located s-expression ADT 与解析器。

- `sexp_t` 表示单个带源码位置的 s-expression。
- `sexp_document_t` 表示一次解析得到的全部顶层 form。
- 所有结构体都不透明，只能通过公开接口函数操作。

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

# int / float / symbol 分类

每个 word 按以下顺序整体匹配：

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

解析器不会把 libc `strtod` 的特殊值当作 float；float 判定由 lexer 的 `lexer_word_is_float` 严格完成。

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

# 语法与归一化

- 空白被忽略。
- 以 `;` 开头的一个 word 到行尾是行注释，注释不产生节点。
  如果 `;` 出现在 word 内部，则属于 symbol 内容。
- 双引号字符串由 lexer 解码常见反斜杠转义；未知转义是错误。
- 整数和浮点数分别解析为 `int64_t` 和 `double`。
- 其他 word 解析为 symbol。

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

语法错误会向 `stderr` 输出带 pathname、行号和列号的诊断，然后 `exit(1)`：

- 括号不匹配；
- 意外的关闭括号；
- 未闭合的字符串；
- 未知字符串转义；
- 引号后缺少 operand；
- 输入提前结束。

# 生命周期

- `parse_sexp_document` 的输出 region 拥有 document、全部 sexp 节点、字符串、元素数组和 pathname 副本。
- 输入 `source` 仅在解析期间借用，返回的 AST 不引用源码。
- lexer 与 token 等解析中间数据放在内部临时 region，解析返回前释放。
- 访问器返回的指针在 region 存活期间有效，并且不可修改。
