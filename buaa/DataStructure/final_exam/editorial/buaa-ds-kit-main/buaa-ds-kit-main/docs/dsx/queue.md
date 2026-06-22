# `dsx/queue.h`

## 总览

`dsx/queue.h` 使用 `DSX_DECLARE_QUEUE` 为指定元素类型生成队列。队列使用自动扩容的循环数组保存元素，入队和出队为摊还 $O(1)$。

```c
#include "dsx/queue.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_QUEUE(Prefix, Type)` | 使用默认值语义生成队列 |
| 宏 | `DSX_DECLARE_QUEUE(Prefix, Type, ops)` | 使用自定义元素生命周期操作生成队列 |
| 生成结构体 | `Prefix_Queue` | 队列对象 |
| 生成函数 | `Prefix_init()` | 初始化队列 |
| 生成函数 | `Prefix_destroy()` | 析构元素并释放内部数组 |
| 生成函数 | `Prefix_clear()` | 清空元素但保留容量 |
| 生成函数 | `Prefix_empty()` | 判断队列空 |
| 生成函数 | `Prefix_size()` | 取得元素个数 |
| 生成函数 | `Prefix_capacity()` | 取得容量 |
| 生成函数 | `Prefix_reserve()` | 预留容量 |
| 生成函数 | `Prefix_enqueue()` | 复制入队 |
| 生成函数 | `Prefix_enqueue_copy()` | 从指针指向的源元素复制入队 |
| 生成函数 | `Prefix_enqueue_move()` | 从指针指向的源元素移动入队 |
| 生成函数 | `Prefix_dequeue()` | 出队 |
| 生成函数 | `Prefix_peek()` | 读取队头但不删除 |

3 参数形式的 `ops` 形如 `void ops(DsxElementOp op, const Type* src, Type* dest)`，用于管理拥有资源的元素。

## API 参考

### `DSX_DECLARE_QUEUE(Prefix, Type)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的队列 API，使用默认值语义。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 队列元素类型 |

### `DSX_DECLARE_QUEUE(Prefix, Type, ops)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的队列 API，并在复制、移动和析构元素时调用 `ops`。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 队列元素类型 |
| `ops` | 元素生命周期操作函数或宏 |

### `Prefix_Queue`

```c
typedef struct Prefix_Queue {
    Type* data;
    int size;
    int capacity;
    int front;
} Prefix_Queue;
```

`data` 为内部循环数组，`size` 为当前元素个数，`capacity` 为容量，`front` 为队头下标。元素可能环绕存放，用户通常不应直接依赖内部顺序。

### `Prefix_init()`

```c
DsxStatus Prefix_init(Prefix_Queue* queue, int initial_capacity);
```

初始化队列并分配内部数组。`initial_capacity` 可以为 `0`，此时实际容量为 `1`。

返回值：成功返回 `DSX_OK`；`queue == NULL` 或 `initial_capacity < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Queue* queue);
```

按队头到队尾顺序析构所有有效元素，释放内部数组，并把字段置零。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`

```c
void Prefix_clear(Prefix_Queue* queue);
```

析构所有有效元素并把队列置空，但保留已分配容量。队列无效时不做任何操作。

### `Prefix_empty()`

```c
int Prefix_empty(Prefix_Queue* queue);
```

判断队列是否为空。`queue == NULL` 时返回非零。

### `Prefix_size()`

```c
int Prefix_size(Prefix_Queue* queue);
```

返回当前元素个数。`queue == NULL` 时返回 `0`。

### `Prefix_capacity()`

```c
int Prefix_capacity(Prefix_Queue* queue);
```

返回当前容量。`queue == NULL` 时返回 `0`。

### `Prefix_reserve()`

```c
DsxStatus Prefix_reserve(Prefix_Queue* queue, int capacity);
```

确保容量至少为 `capacity`。若需要扩容，会按队头到队尾顺序移动元素，并把 `front` 重置为 `0`。

返回值：成功返回 `DSX_OK`；队列无效或 `capacity < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_enqueue()`

```c
DsxStatus Prefix_enqueue(Prefix_Queue* queue, Type value);
```

把 `value` 复制插入队尾。该函数是值类型便利接口；保存资源的元素应优先使用 `Prefix_enqueue_copy()` 或 `Prefix_enqueue_move()`。

返回值：成功返回 `DSX_OK`；队列无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_enqueue_copy()`

```c
DsxStatus Prefix_enqueue_copy(Prefix_Queue* queue, const Type* value);
```

从 `value` 指向的源元素复制构造一个新队尾元素。

返回值：成功返回 `DSX_OK`；队列无效或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_enqueue_move()`

```c
DsxStatus Prefix_enqueue_move(Prefix_Queue* queue, Type* value);
```

从 `value` 指向的源元素移动构造一个新队尾元素。移动后源元素仍必须可析构。

返回值：成功返回 `DSX_OK`；队列无效或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_dequeue()`

```c
DsxStatus Prefix_dequeue(Prefix_Queue* queue, Type* out);
```

删除队头。`out != NULL` 时把队头移动构造到 `out`；`out == NULL` 时只删除并析构队头。

返回值：成功返回 `DSX_OK`；队列无效返回 `DSX_INVALID`；队列为空返回 `DSX_EMPTY`。

### `Prefix_peek()`

```c
DsxStatus Prefix_peek(Prefix_Queue* queue, Type* out);
```

复制读取队头但不删除。`out` 必须指向可写存储；对于拥有资源的元素，调用者之后应按元素规则释放 `out`。

返回值：成功返回 `DSX_OK`；队列无效或 `out == NULL` 返回 `DSX_INVALID`；队列为空返回 `DSX_EMPTY`。

## 示例

```c
#include "dsx/queue.h"

DSX_DECLARE_QUEUE(IntQueue, int)

int main(void) {
    IntQueue_Queue queue;
    int front;

    IntQueue_init(&queue, 0);
    IntQueue_enqueue(&queue, 1);
    IntQueue_enqueue(&queue, 2);
    IntQueue_dequeue(&queue, &front);
    IntQueue_destroy(&queue);
    return front == 1 ? 0 : 1;
}
```
