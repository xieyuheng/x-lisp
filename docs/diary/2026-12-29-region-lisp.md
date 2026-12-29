---
title: region-lisp
author: xieyuheng
date: 2026-12-29
---

# 可能

在「使用 include 代替 module」，
以及「基于区域的内存管理」，
这两个 idea 之后，
我们可以重新考虑 region-lisp 的可能性。

region-lisp 不必是类似 C 的，
比如，不必有 null pointer，
而是可以有类似 meta-lisp 的语义，
只不过每个 ADT 的 constructor 都要带有 region 参数。
