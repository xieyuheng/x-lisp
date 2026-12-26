---
title: AI Agent 工作指南
---

**使用中文进行内部推理和思考。**

# 前言

引用 package 名时使用 `[package-name]` 格式（如 [std.ts]、[xvm.c]、[meta-lisp.meta]）。

AI agent 应用中文回答用户的问题。

# 子项目

**JS/TS monorepo**（`pnpm-workspace.yaml` — `packages/*.ts`）：

- [std.ts] — 基础库
- [cli.ts] — CLI 框架
- [ppml.ts] — 格式化打印
- [sexp.ts] — S 表达式解析器
- [basic-lisp.ts] — basic-lisp IR
- [xvm-lisp.ts] — xvm-lisp 汇编/反汇编 + TLV
- [x86-lisp.ts] — x86-lisp 汇编，输出 ELF relocatable object（独立于编译器）
- [meta-lisp.ts] — **引导编译器**，为 `.meta` package 提供根目录 `bin/meta-lisp.ts` 编译器

**C packages**（共享 `builders/make/c.mk`）：

- [base.c] — region-based 内存管理风格的基础库，[std.c] 的迁移目标
- [std.c] — 传统 malloc/free 风格的基础库
- [cli.c] — CLI 库
- [xvm.c] — 共享运行时与 xvm 虚拟机（值类型、GC、解析器、内建函数、VM）

**`.meta` packages** — meta-lisp 源码，通过 [meta-lisp.ts] 构建/运行：

- [meta-builtin.meta] — 内置函数声明
- [meta-example.meta] — 测试/演示 package
- [meta-error.meta] — 错误模块测试（类型错误是预期输出）
- [meta-lisp.meta] — **自举编译器（WIP）**

# 依赖链

1. `pnpm install`
2. C：[std.c] → [cli.c] → [xvm.c]；[base.c] 独立构建与测试，当前尚未被下游依赖
3. JS：[std.ts] → [cli.ts]/[ppml.ts]/[sexp.ts] → [basic-lisp.ts]/[xvm-lisp.ts] → [meta-lisp.ts]
   （[x86-lisp.ts] 独立于编译器，不参与编译管线）
4. `.meta` 测试依赖 [meta-lisp.ts] 编译器

顶层 `scripts/all.sh` 按 stage 顺序驱动全部阶段。

# 工作流

查看项目根目录中的脚本 `./scripts`。

## C 工作流

- 小写 `makefile`（不是 `Makefile`），包含 `builders/make/c.mk`
- 需要 **GNU parallel**（缺它 `make test` 会失败）
- 三种测试后缀：`*.test.c`（运行）、`*.snapshot.c`（stdout → `*.out`）、`*.exe.c`（只编译不运行）
- 测试通过 `find src -name '*.test.c'` 自动发现
- 构建产物与源码同目录，已被 gitignore
- 始终 `#include "index.h"`，依赖通过 `deps.h` 声明
- **不要猜测 API 用法** — 先读对应 module 的 `*.h`，了解公开 API 后再编码
- **修改前应加载 `scalable-c` skill**

## JS/TS 工作流

- Node 原生 test runner（`node --test`），测试与源码同目录（`src/**/*.test.ts`）
- ESM only，相对 import 必须带 `.ts` 扩展名，Node 内置模块用 `node:` 前缀
- Oxfmt 格式化（每个 package 的 `.oxfmtrc.json`），无 ESLint

### 编码规范

- **禁止未初始化变量**。不用 `let x: Type` 声明后再在下文赋初值。
  有分支逻辑时，抽出小函数封装——始终用返回值给出初始化的结果：

  ```typescript
  // 不好 — let 先声明，分支里再赋值
  let pkgName: string
  let modName: string
  if (slashIndex !== -1) {
    pkgName = raw.slice(0, slashIndex)
    modName = raw.slice(slashIndex + 1)
  } else {
    pkgName = "self"
    modName = raw
  }

  // 好 — 抽纯函数，调用方拿到已初始化的结果
  function parse(raw: string): { pkgName: string; modName: string } {
    const i = raw.indexOf("/")
    if (i === -1) return { pkgName: "self", modName: raw }
    return { pkgName: raw.slice(0, i), modName: raw.slice(i + 1) }
  }
  const { pkgName, modName } = parse(stmt.modName)
  ```

## meta-lisp 工作流

- **meta-lisp 是一门新的 Lisp 方言**，有语法问题应先查阅文档，不要套用其他 Lisp（如 Scheme、Common Lisp）的语法约定
- 标准流程：check → build → test（各 `.meta` package 的 scripts 接口以 `packages/*/scripts/` 实际内容为准，如 [meta-error.meta] 无 build）
- **不要猜测 API 用法** — 优先使用 [meta-builtin.meta] 中已定义的内建函数，需要新函数时再到 `meta-builtin.meta/src/` 下查看声明
- `meta-error.meta` 的类型错误是**预期输出**，不要误判为 bug
- **变量名可以用完整单词如 `list`/`hash`/`set`** — meta-lisp 与 Scheme 一样是单一命名空间（Lisp-1），但容器通过 `(@list ...)`、`(@set ...)`、`(@hash ...)` 等 `@` 前缀特殊语法构造，而非函数作用（如 Scheme 的 `(list ...)`），因此这些名字作变量不会遮蔽任何内建构造器。禁止 `lst`/`acc` 等无意义缩写

# 技能指引

Agent 应在对应场景主动加载 skill：

| 场景                  | 加载 Skill        |
|-----------------------|-------------------|
| 编写或修改 C 代码     | `scalable-c`      |
| 重构、设计新模块      | `oop-thinking`    |
| 解决复杂问题          | `how-to-solve-it` |
| 用户提出设计/实现需求 | `design-partner`  |

# 设计原则

- **不求改动最小，求结构最优。**
  方案选择的标准是架构的清晰性、一致性和可扩展性。
  "改动小"不构成设计论据。实现成本在确定最优结构之后再考虑。

# 禁止事项

- **不要直接调用 `make`** — 用各 package 的 `scripts/`
- **不要跳过 `./scripts/all.sh`** — 改动完成后必须在 repo 根目录跑完整测试
- **不要用管道或截断方式运行全量测试** — 管道会掩盖退出码，无法判断成败；直接运行并检查退出码
- **不要主动提交代码** — 只有用户明确要求提交时才执行 `git commit`
- **C 代码不要直接 `#include "foo.h"`** — 始终 `#include "index.h"`
