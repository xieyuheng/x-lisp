---
title: region
---

「区域式内存管理」（region-based memory management）：

- 每个区域代表一个「生命周期」（lifetime）。
- 所有对象从 `region` 分配，没有逐对象的 `free`。
- 对象一直有效，直到 `region_clear`、`region_rewind` 回退到它之前，或 `region_free`。
- region 内的旧分配不会因为后续分配而移动，因此已有指针保持有效。

# API

```c
region_t *make_region(void);
void region_free(region_t *self);
void region_clear(region_t *self);

void *region_alloc(region_t *self, size_t size);
void *region_alloc_zeroed(region_t *self, size_t size);
void *region_alloc_aligned(region_t *self, size_t size, size_t alignment);
void *region_alloc_zeroed_aligned(region_t *self, size_t size, size_t alignment);

region_mark_t region_mark(const region_t *self);
void region_rewind(region_t *self, region_mark_t mark);
```

`region_alloc*` 返回的指针至少满足 `_Alignof(max_align_t)` 对齐（与 `malloc` 一致）。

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

# 生命周期规则

- **对象没有独立生命周期**：对象由 region 统一拥有，只能通过 `region_clear` 或 `region_free` 整体回收。
- **region_free 后全部失效**：所有从该 region 分配的指针都不能再使用。
- **region_clear 后全部失效**：所有对象失效，但 region 本身可继续使用。
- **mark 属于创建它的 region**：不能把 mark 用于其他 region。
- **mark 必须按 LIFO 使用**：先 mark 的后 rewind；更早 mark 的 rewind 会使更新的 mark 失效。
- **允许重复 rewind 同一 mark**：只要该 mark 仍然有效。
- **region_clear 会使旧 mark 失效**。
- **容器扩容不回收旧 buffer**：`array`、`buffer`、`hash` 等扩容产生的旧分配会保留到 region 重置。
