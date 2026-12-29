---
title: region-lisp
author: xieyuheng
date: 2026-12-29
---

# 可能

在想到「使用 include 代替 module」，
和「基于区域的内存管理」，
以及 `define-object-type`，这几个 idea 之后，
我们可以重新考虑 region-lisp 的可能性。

region-lisp 不必是类似 C 的，
比如，不必有 null pointer，
而是可以有类似 meta-lisp 的语义，
只不过每个 ADT 的 constructor 都要带有 region 参数。

# 特性

需要舍弃 meta-lisp 的很多特性：

- 舍弃用 GC 实现的、一般的 lambda 与 closure。
  因为每次出现 closure 都需要给出所属的 region，
  这样用起来很不方便。

- 舍弃 auto currying。
  因为 auto currying 是用编译时生成 closure 来实现的。

需要增加的特性：

- 舍弃 lambda 之后，需要实现循环相关的语法，
  可以设计 `for` 和 `while` 循环语法。

- `define-object-type` 内部可以带有 closure，
  也就是局部 `define` 的函数。
  因为这些 closure 的生命周期显然与
  object 自身的生命周期等同。

# 对象

`define-object-type` 语法，
就是 region-lisp 可以带有 null pointer 的原因，
因为在 C 中，我们是通过对尚未初始化的 field 赋值，
来实现 object constructor 的，
这就需要 null field，进而也就需要 null pointer。

而 `define-object-type` 语法避免了「尚未初始化的 field」。

在 `define-object-type` 之外，
我们继续沿用 meta-lisp 的 ADT 语法，
只不过每个构造子都带有 region 参数。

# 非底层

这样 region-lisp 就不是类似 C 的底层语言，
因为我们不能处理无类型的内存指针，
且没有 `region-alloc` 这个 API。

所有带有 region 参数，
需要从 region 中分配内存的函数，
都是语言自身生成的「构造子」。

由于没有底层 alloc API，
此时 region 作为 lifetime 的意义更明显了。
