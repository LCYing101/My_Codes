# `dsx/stack.h`

## 总览

`dsx/stack.h` 使用 `DSX_DECLARE_STACK` 为指定元素类型生成栈。栈使用动态数组保存元素，容量不足时自动扩容，进栈和出栈为摊还 $O(1)$。

```c
#include "dsx/stack.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_STACK(Prefix, Type)` | 使用默认值语义生成栈 |
| 宏 | `DSX_DECLARE_STACK(Prefix, Type, ops)` | 使用自定义元素生命周期操作生成栈 |
| 生成结构体 | `Prefix_Stack` | 栈对象 |
| 生成函数 | `Prefix_init()` | 初始化栈 |
| 生成函数 | `Prefix_destroy()` | 析构元素并释放内部数组 |
| 生成函数 | `Prefix_clear()` | 清空元素但保留容量 |
| 生成函数 | `Prefix_empty()` | 判断栈空 |
| 生成函数 | `Prefix_size()` | 取得元素个数 |
| 生成函数 | `Prefix_capacity()` | 取得容量 |
| 生成函数 | `Prefix_reserve()` | 预留容量 |
| 生成函数 | `Prefix_push()` | 复制进栈 |
| 生成函数 | `Prefix_push_copy()` | 从指针指向的源元素复制进栈 |
| 生成函数 | `Prefix_push_move()` | 从指针指向的源元素移动进栈 |
| 生成函数 | `Prefix_pop()` | 出栈 |
| 生成函数 | `Prefix_peek()` | 读取栈顶但不删除 |

2 参数形式适合 `int`、`double`、普通结构体等可直接赋值的类型。3 参数形式的
`ops` 形如 `void ops(DsxElementOp op, const Type* src, Type* dest)`，适合元素内部拥有资源的类型。

## API 参考

### `DSX_DECLARE_STACK(Prefix, Type)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的栈 API，使用默认值语义。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 栈元素类型 |

### `DSX_DECLARE_STACK(Prefix, Type, ops)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的栈 API，并在复制、移动和析构元素时调用 `ops`。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 栈元素类型 |
| `ops` | 元素生命周期操作函数或宏 |

### `Prefix_Stack`

```c
typedef struct Prefix_Stack {
    Type* data;
    int size;
    int capacity;
} Prefix_Stack;
```

`data` 为内部动态数组，`size` 为当前元素个数，`capacity` 为容量。成功初始化后应调用 `Prefix_destroy()`。

### `Prefix_init()`

```c
DsxStatus Prefix_init(Prefix_Stack* stack, int initial_capacity);
```

初始化栈并分配内部数组。`initial_capacity` 可以为 `0`，此时实际容量为 `1`。

返回值：成功返回 `DSX_OK`；`stack == NULL` 或 `initial_capacity < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Stack* stack);
```

析构所有有效元素，释放内部数组，并把字段置零。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`

```c
void Prefix_clear(Prefix_Stack* stack);
```

析构所有有效元素并把 `size` 置为 `0`，但保留已分配容量。栈无效时不做任何操作。

### `Prefix_empty()`

```c
int Prefix_empty(Prefix_Stack* stack);
```

判断栈是否为空。`stack == NULL` 时返回非零。

### `Prefix_size()`

```c
int Prefix_size(Prefix_Stack* stack);
```

返回当前元素个数。`stack == NULL` 时返回 `0`。

### `Prefix_capacity()`

```c
int Prefix_capacity(Prefix_Stack* stack);
```

返回当前容量。`stack == NULL` 时返回 `0`。

### `Prefix_reserve()`

```c
DsxStatus Prefix_reserve(Prefix_Stack* stack, int capacity);
```

确保容量至少为 `capacity`。若需要扩容，会把已有元素移动构造到新缓冲区，再析构旧缓冲区中的元素。

返回值：成功返回 `DSX_OK`；栈无效或 `capacity < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push()`

```c
DsxStatus Prefix_push(Prefix_Stack* stack, Type value);
```

把 `value` 复制进栈。该函数是值类型便利接口；保存资源的元素应优先使用 `Prefix_push_copy()` 或 `Prefix_push_move()`。

返回值：成功返回 `DSX_OK`；栈无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_copy()`

```c
DsxStatus Prefix_push_copy(Prefix_Stack* stack, const Type* value);
```

从 `value` 指向的源元素复制构造一个新栈顶元素。

返回值：成功返回 `DSX_OK`；栈无效或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_move()`

```c
DsxStatus Prefix_push_move(Prefix_Stack* stack, Type* value);
```

从 `value` 指向的源元素移动构造一个新栈顶元素。移动后源元素仍必须可析构。

返回值：成功返回 `DSX_OK`；栈无效或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_pop()`

```c
DsxStatus Prefix_pop(Prefix_Stack* stack, Type* out);
```

删除栈顶。`out != NULL` 时把栈顶移动构造到 `out`；`out == NULL` 时只删除并析构栈顶。

返回值：成功返回 `DSX_OK`；栈无效返回 `DSX_INVALID`；栈为空返回 `DSX_EMPTY`。

### `Prefix_peek()`

```c
DsxStatus Prefix_peek(Prefix_Stack* stack, Type* out);
```

复制读取栈顶但不删除。`out` 必须指向可写存储；对于拥有资源的元素，调用者之后应按元素规则释放 `out`。

返回值：成功返回 `DSX_OK`；栈无效或 `out == NULL` 返回 `DSX_INVALID`；栈为空返回 `DSX_EMPTY`。

## 示例

```c
#include "dsx/stack.h"

DSX_DECLARE_STACK(IntStack, int)

int main(void) {
    IntStack_Stack stack;
    int top;

    IntStack_init(&stack, 0);
    IntStack_push(&stack, 1);
    IntStack_push(&stack, 2);
    IntStack_pop(&stack, &top);
    IntStack_destroy(&stack);
    return top == 2 ? 0 : 1;
}
```
