# `dsx/pqueue.h`

## 总览

`dsx/pqueue.h` 使用 `DSX_DECLARE_PQUEUE` 为指定元素类型生成优先队列。优先队列
使用线性数组保存二叉堆，数组由队列对象自己动态分配和释放。

```c
#include "dsx/pqueue.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_PQUEUE(Prefix, Type)` | 使用默认 `<` 比较生成小顶优先队列 |
| 宏 | `DSX_DECLARE_PQUEUE(Prefix, Type, cmp)` | 使用自定义优先级比较生成优先队列 |
| 生成结构体 | `Prefix_PQueue` | 优先队列对象 |
| 生成函数 | `Prefix_init()` | 初始化并分配内部数组 |
| 生成函数 | `Prefix_destroy()` | 释放内部数组 |
| 生成函数 | `Prefix_clear()` | 清空元素但保留容量 |
| 生成函数 | `Prefix_empty()` | 判断队列空 |
| 生成函数 | `Prefix_full()` | 判断队列满 |
| 生成函数 | `Prefix_size()` | 取得元素个数 |
| 生成函数 | `Prefix_capacity()` | 取得容量 |
| 生成函数 | `Prefix_push()` | 插入元素 |
| 生成函数 | `Prefix_pop()` | 弹出优先级最高的元素 |
| 生成函数 | `Prefix_peek()` | 查看优先级最高的元素 |

2 参数形式使用标准 `<` 运算符，得到小顶优先队列。3 参数形式使用 `cmp(a, b)`
判断 `a` 的优先级是否高于 `b`。

## API 参考

### `DSX_DECLARE_PQUEUE(Prefix, Type)`

声明并定义一组以 `Prefix` 为前缀、保存 `Type` 值的优先队列 API，使用
`a < b` 维护小顶堆。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 队列元素类型 |

返回值：宏本身无返回值；展开后会生成下列 API。

### `DSX_DECLARE_PQUEUE(Prefix, Type, cmp)`

使用自定义优先级比较生成优先队列。`cmp(a, b)` 返回非零表示 `a` 的优先级高于
`b`。

参数与 2 参数形式相同，额外的 `cmp` 参数为优先级判断函数或宏。

### `Prefix_PQueue`

```c
typedef struct Prefix_PQueue {
    Type* data;
    int size;
    int capacity;
} Prefix_PQueue;
```

优先队列对象。`data` 为内部动态数组，`size` 为当前元素个数，`capacity` 为容量。

### `Prefix_init()`

```c
DsxStatus Prefix_init(Prefix_PQueue* queue, int capacity);
```

初始化队列并分配内部数组。

返回值：成功返回 `DSX_OK`；`queue == NULL` 或 `capacity <= 0` 返回
`DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_PQueue* queue);
```

释放内部数组，并把字段置零。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`

```c
void Prefix_clear(Prefix_PQueue* queue);
```

清空元素但保留已分配容量。参数为 `NULL` 时不做任何操作。

### 查询函数

```c
int Prefix_empty(Prefix_PQueue* queue);
int Prefix_full(Prefix_PQueue* queue);
int Prefix_size(Prefix_PQueue* queue);
int Prefix_capacity(Prefix_PQueue* queue);
```

分别判断空、判断满、返回元素个数和返回容量。参数为 `NULL` 时，空判断返回
非零，其他数量查询返回 `0`。

### `Prefix_push()`

```c
DsxStatus Prefix_push(Prefix_PQueue* queue, Type value);
```

插入元素并维护堆序。

返回值：成功返回 `DSX_OK`；队列无效返回 `DSX_INVALID`；队列满返回
`DSX_FULL`。

### `Prefix_pop()`

```c
DsxStatus Prefix_pop(Prefix_PQueue* queue, Type* out);
```

弹出优先级最高的元素。

返回值：成功返回 `DSX_OK`；队列或 `out` 无效返回 `DSX_INVALID`；队列空返回
`DSX_EMPTY`。

### `Prefix_peek()`

```c
DsxStatus Prefix_peek(Prefix_PQueue* queue, Type* out);
```

读取优先级最高的元素但不删除。返回值语义与 `Prefix_pop()` 相同。

## 示例

### 小顶优先队列

```c
#include "dsx/pqueue.h"

DSX_DECLARE_PQUEUE(IntQueue, int)

int main(void) {
    IntQueue_PQueue queue;
    int top;

    IntQueue_init(&queue, 8);
    IntQueue_push(&queue, 5);
    IntQueue_push(&queue, 1);
    IntQueue_pop(&queue, &top);
    IntQueue_destroy(&queue);
    return top == 1 ? 0 : 1;
}
```
