# region

下面讨论具体的 `region_t` 结构设计。

- unsigned char 可否用 uint_8？
- 用 assert 禁止 size == 0
- 不要实现通用的 region_alloc_internal 函数，
  这样不利于优化。
  分别为每个 api 函数实现具体的代码，
  可以抽出来复用的逻辑。

# self-hosting

[meta-lisp.meta] [review] env.meta
[meta-lisp.meta] [review] apply.meta
[meta-lisp.meta] [review] evaluate.meta

[meta-lisp.meta] 110-locate-pass.meta
[meta-lisp.meta] 120-check-pass.meta
[meta-lisp.meta] 130-shrink-pass.meta
[meta-lisp.meta] 115-uniquify-pass.meta
[meta-lisp.meta] 150-lift-lambda-pass.meta
[meta-lisp.meta] 160-unnest-operand-pass.meta
[meta-lisp.meta] 170-explicate-control-pass.meta
[meta-lisp.meta] 180-codegen-pass.meta

# xvm

[xvm.c] review xvm.c 代码

# 游戏引擎

pico-8 uxn love2d gedot
