---
title: region
---

所谓「基于区域的内存分配」（region-based memory allocation），
也可以理解为「如何在 C 中不使用 malloc 的情况下编程」。

想法极为简单，
就是给每个需要分配内存的函数，
都带一个 region 参数，
需要分配内存时，
就分配到这个 region 中。

这等价于对「用函数调用栈来分配内存」的推广，
每个 region 都是一个更灵活的栈。

# 显式的声明周期

在使用 `malloc` 时，
所构造的数据的「声明周期」（lifetime）隐藏在代码逻辑中，
需要手动逐个释放内存。

「基于区域的内存分配」可以理解为将所构造的数据的「生命周期」分组，
一个「区域」就代表一个运行时显式表示的「生命周期」。

释放内存的颗粒度从「逐个数据释放」，
改为依照「生命周期」释放。

# API

```c
region_t *make_region(void);
void region_free(region_t *self);

void *region_alloc(region_t *self, size_t size);
void *region_alloc_zeroed(region_t *self, size_t size);
void *region_alloc_aligned(region_t *self, size_t size, size_t alignment);
void *region_alloc_zeroed_aligned(region_t *self, size_t size, size_t alignment);

void region_clear(region_t *self);

region_mark_t region_mark(const region_t *self);
void region_rewind(region_t *self, region_mark_t mark);
```

`region_alloc*` 返回的指针至少满足 `REGION_MALLOC_ALIGNMENT` 对齐（与 `malloc` 一致）。
在非 MSVC 平台上该宏展开为 `_Alignof(max_align_t)`；MSVC 的 UCRT 头文件在 C 模式下不提供 `max_align_t`，因此使用 `2 * sizeof(void *)`。

# 生命周期规则

- **对象没有独立生命周期**：对象由 region 统一拥有，只能通过 `region_clear` 或 `region_free` 整体回收。
- **region_free 后全部失效**：所有从该 region 分配的指针都不能再使用。
- **region_clear 后全部失效**：所有对象失效，但 region 本身可继续使用。
- **mark 属于创建它的 region**：不能把 mark 用于其他 region。
- **mark 必须按 LIFO 使用**：先 mark 的后 rewind；更早 mark 的 rewind 会使更新的 mark 失效。
- **允许重复 rewind 同一 mark**：只要该 mark 仍然有效。
- **region_clear 会使旧 mark 失效**。
- **容器扩容不回收旧 buffer**：`array`、`buffer`、`hash` 等扩容产生的旧分配会保留到 region 重置。

# 典型使用方式

## 1. 一次请求一个 region

最简单的用法：为一次任务创建 region，任务结束时整体释放。

```c
void handle_request(const char *input) {
  region_t *region = make_region();

  request_t *request = parse_request(region, input);
  response_t *response = handle(region, request);
  send_response(response);

  region_free(region);
}
```

## 2. 用 mark/rewind 管理临时内存

循环中产生大量临时数据时，用 mark/rewind 控制内存增长。

```c
for (size_t i = 0; i < count; i++) {
  region_mark_t mark = region_mark(region);

  temp_t *temp = make_temp(region, i);
  consume(temp);

  region_rewind(region, mark);
}
```

`region_rewind` 会回收 mark 之后分配的所有 chunk 和对象。

## 3. 用临时 region 保护输出 region

当一个函数要产生最终结果，但内部需要大量临时分配时，使用两个 region：

```c
result_t *build_result(region_t *output_region, const char *input) {
  region_t *temp = make_region();

  parsed_t *parsed = parse(temp, input);
  result_t *result = make_result(output_region, parsed);

  region_free(temp);
  return result;
}
```

`output_region` 只保留最终结果，内部临时数据随 `temp` 一起释放。

## 4. 清空并复用 region

如果同一批工作反复执行，可以保留 region 的分块，只清空内容：

```c
region_clear(region);
// region 回到初始状态，可再次使用
```
