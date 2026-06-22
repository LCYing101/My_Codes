# `dsx/vector.h`

## 总览

`dsx/vector.h` 使用 `DSX_DECLARE_VECTOR` 为指定元素类型生成动态数组。数组内部
缓冲区由 `Vector` 对象自己分配和释放，容量不足时自动扩容。

```c
#include "dsx/vector.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 枚举 | `DsxElementOp` / `DsxVectorOp` | 元素生命周期操作类型 |
| 宏 | `DSX_DECLARE_VECTOR(Prefix, Type)` | 使用默认值语义生成动态数组 |
| 宏 | `DSX_DECLARE_VECTOR(Prefix, Type, ops)` | 使用自定义元素构造、赋值和析构操作生成动态数组 |
| 生成结构体 | `Prefix_Vector` | 动态数组对象 |
| 生成函数 | `Prefix_init()` | 初始化并分配内部数组 |
| 生成函数 | `Prefix_destroy()` | 析构元素并释放内部数组 |
| 生成函数 | `Prefix_clear()` | 清空元素但保留容量 |
| 生成函数 | `Prefix_size()` | 取得元素个数 |
| 生成函数 | `Prefix_capacity()` | 取得当前容量 |
| 生成函数 | `Prefix_empty()` | 判断数组是否为空 |
| 生成函数 | `Prefix_reserve()` | 预留容量 |
| 生成函数 | `Prefix_resize()` | 改变元素个数 |
| 生成函数 | `Prefix_push_back()` | 在末尾复制追加元素 |
| 生成函数 | `Prefix_push_back_copy()` | 从指针指向的源元素复制追加 |
| 生成函数 | `Prefix_push_back_move()` | 从指针指向的源元素移动追加 |
| 生成函数 | `Prefix_pop_back()` | 弹出末尾元素 |
| 生成函数 | `Prefix_at()` | 取得内部元素指针 |
| 生成函数 | `Prefix_get()` | 复制读取元素 |
| 生成函数 | `Prefix_set()` | 复制替换元素 |
| 生成函数 | `Prefix_set_copy()` | 从指针指向的源元素复制替换 |
| 生成函数 | `Prefix_set_move()` | 从指针指向的源元素移动替换 |
| 生成函数 | `Prefix_insert()` | 在指定位置复制插入元素 |
| 生成函数 | `Prefix_insert_copy()` | 从指针指向的源元素复制插入 |
| 生成函数 | `Prefix_insert_move()` | 从指针指向的源元素移动插入 |
| 生成函数 | `Prefix_remove_at()` | 删除指定位置元素 |

2 参数形式适合 `int`、`double`、普通结构体等可以直接赋值的类型。3 参数形式适合
元素本身拥有资源的类型，例如元素中保存需要释放的指针。

## 生命周期操作

### `DsxElementOp` / `DsxVectorOp`

```c
typedef enum DsxElementOp {
    DSX_OP_DEFAULT_CONSTRUCT,
    DSX_OP_COPY_CONSTRUCT,
    DSX_OP_MOVE_CONSTRUCT,
    DSX_OP_DESTROY,
    DSX_OP_COPY_ASSIGN,
    DSX_OP_MOVE_ASSIGN
} DsxElementOp;

typedef DsxElementOp DsxVectorOp;
```

自定义操作函数的形式为：

```c
void ops(DsxElementOp op, const Type* src, Type* dest);
```

兼容说明：旧代码仍可使用 `DsxVectorOp` 和 `OPS_*` 名称；它们分别是
`DsxElementOp` 和 `DSX_OP_*` 的兼容别名。

各操作含义如下：

| 操作 | `src` | `dest` | 说明 |
| --- | --- | --- | --- |
| `DSX_OP_DEFAULT_CONSTRUCT` | `NULL` | 未初始化存储 | 构造默认元素 |
| `DSX_OP_COPY_CONSTRUCT` | 已初始化源元素 | 未初始化存储 | 复制构造新元素 |
| `DSX_OP_MOVE_CONSTRUCT` | 已初始化源元素 | 未初始化存储 | 移动构造新元素，源元素之后仍必须可析构 |
| `DSX_OP_DESTROY` | 待析构元素 | `NULL` | 释放元素内部资源 |
| `DSX_OP_COPY_ASSIGN` | 已初始化源元素 | 已初始化目标元素 | 复制赋值 |
| `DSX_OP_MOVE_ASSIGN` | 已初始化源元素 | 已初始化目标元素 | 移动赋值，源元素之后仍必须可析构 |

使用 2 参数形式时，默认操作为：默认构造写入 `{0}`；复制、移动构造和赋值都使用
`*dest = *src`；析构不做任何操作。

## API 参考

### `DSX_DECLARE_VECTOR(Prefix, Type)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的动态数组 API，使用默认值语义。

### `DSX_DECLARE_VECTOR(Prefix, Type, ops)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的动态数组 API，并在移动、复制、
默认构造和析构元素时调用 `ops`。

### `Prefix_Vector`

```c
typedef struct Prefix_Vector {
    Type* data;
    int size;
    int capacity;
} Prefix_Vector;
```

`data` 是内部动态数组，`size` 是当前有效元素数，`capacity` 是已分配容量。用户可
读取字段辅助调试，但通常应通过 API 操作。成功初始化的对象最后应调用
`Prefix_destroy()`。

### `Prefix_init()`

```c
DsxStatus Prefix_init(Prefix_Vector* vec, int initial_capacity);
```

初始化动态数组并分配内部缓冲区。`initial_capacity` 可以为 `0`，此时实际容量为
`1`。

返回值：成功返回 `DSX_OK`；`vec == NULL` 或 `initial_capacity < 0` 返回
`DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Vector* vec);
```

析构所有有效元素，释放内部数组，并把字段置零。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`

```c
void Prefix_clear(Prefix_Vector* vec);
```

析构所有有效元素并把 `size` 置为 `0`，但保留已分配容量。数组无效时不做任何操作。

### 查询函数

```c
int Prefix_size(Prefix_Vector* vec);
int Prefix_capacity(Prefix_Vector* vec);
int Prefix_empty(Prefix_Vector* vec);
```

分别返回元素个数、容量和是否为空。`vec == NULL` 时，数量查询返回 `0`，空判断
返回非零。

### `Prefix_reserve()`

```c
DsxStatus Prefix_reserve(Prefix_Vector* vec, int capacity);
```

确保容量至少为 `capacity`。若需要扩容，会把已有元素移动构造到新缓冲区，再析构旧
缓冲区中的元素。该函数不会缩容。

返回值：成功返回 `DSX_OK`；数组无效或 `capacity < 0` 返回 `DSX_INVALID`；内存
不足返回 `DSX_NOMEM`。

### `Prefix_resize()`

```c
DsxStatus Prefix_resize(Prefix_Vector* vec, int size);
```

改变元素个数。变小时析构被移除的元素；变大时自动扩容并默认构造新增元素。

返回值：成功返回 `DSX_OK`；数组无效或 `size < 0` 返回 `DSX_INVALID`；内存不足
返回 `DSX_NOMEM`。

### 追加元素

```c
DsxStatus Prefix_push_back(Prefix_Vector* vec, Type value);
DsxStatus Prefix_push_back_copy(Prefix_Vector* vec, const Type* value);
DsxStatus Prefix_push_back_move(Prefix_Vector* vec, Type* value);
```

在末尾追加元素。`Prefix_push_back()` 是值类型的便利接口；保存资源的元素应优先使用
`Prefix_push_back_copy()` 或 `Prefix_push_back_move()`，避免 C 按值传参产生未受
`ops` 管理的临时副本。

返回值：成功返回 `DSX_OK`；数组无效或必要指针为空返回 `DSX_INVALID`；内存不足
返回 `DSX_NOMEM`。

### `Prefix_pop_back()`

```c
DsxStatus Prefix_pop_back(Prefix_Vector* vec, Type* out);
```

删除末尾元素。`out != NULL` 时，会把末尾元素移动构造到 `out`，调用者随后负责按
元素类型的规则释放 `out` 中的资源。`out == NULL` 时只删除元素。

返回值：成功返回 `DSX_OK`；数组无效返回 `DSX_INVALID`；数组为空返回
`DSX_EMPTY`。

### 访问与修改

```c
Type* Prefix_at(Prefix_Vector* vec, int index);
DsxStatus Prefix_get(Prefix_Vector* vec, int index, Type* out);
DsxStatus Prefix_set(Prefix_Vector* vec, int index, Type value);
DsxStatus Prefix_set_copy(Prefix_Vector* vec, int index, const Type* value);
DsxStatus Prefix_set_move(Prefix_Vector* vec, int index, Type* value);
```

`Prefix_at()` 返回内部元素指针，越界或数组无效时返回 `NULL`。`Prefix_get()` 把元素
复制构造到 `out`。`Prefix_set()` 是值类型便利接口；保存资源的元素应优先使用
`Prefix_set_copy()` 或 `Prefix_set_move()`。

返回值：成功返回 `DSX_OK`；数组无效、下标越界或必要指针为空返回
`DSX_INVALID`。

### 插入与删除

```c
DsxStatus Prefix_insert(Prefix_Vector* vec, int index, Type value);
DsxStatus Prefix_insert_copy(Prefix_Vector* vec, int index, const Type* value);
DsxStatus Prefix_insert_move(Prefix_Vector* vec, int index, Type* value);
DsxStatus Prefix_remove_at(Prefix_Vector* vec, int index, Type* out);
```

`Prefix_insert*()` 在 `index` 位置插入元素，允许 `index == size`，此时等价于末尾
追加。`Prefix_remove_at()` 删除 `index` 位置元素，后续元素向前移动；`out != NULL`
时，被删除元素会移动构造到 `out`。

返回值：成功返回 `DSX_OK`；数组无效、下标越界或必要指针为空返回
`DSX_INVALID`；扩容失败返回 `DSX_NOMEM`。

## 示例

### 整数动态数组

```c
#include "dsx/vector.h"

DSX_DECLARE_VECTOR(IntVector, int)

int main(void) {
    IntVector_Vector vec;
    int value;

    if (IntVector_init(&vec, 0) != DSX_OK) return 1;
    IntVector_push_back(&vec, 10);
    IntVector_push_back(&vec, 20);
    IntVector_get(&vec, 1, &value);
    IntVector_destroy(&vec);
    return value == 20 ? 0 : 1;
}
```

### 拥有指针资源的元素

```c
#include <stdlib.h>
#include "dsx/vector.h"

typedef struct Box {
    int* value;
} Box;

static inline void box_ops(DsxVectorOp op, const Box* src, Box* dest) {
    Box* mutable_src;

    switch (op) {
        case OPS_DEFAULT_CONSTRUCT:
            dest->value = (int*)malloc(sizeof(int));
            if (dest->value != NULL) *dest->value = 0;
            break;
        case OPS_COPY_CONSTRUCT:
            dest->value = (int*)malloc(sizeof(int));
            if (dest->value != NULL) *dest->value = *src->value;
            break;
        case OPS_MOVE_CONSTRUCT:
            mutable_src = (Box*)src;
            dest->value = mutable_src->value;
            mutable_src->value = NULL;
            break;
        case OPS_DESTROY:
            mutable_src = (Box*)src;
            free(mutable_src->value);
            mutable_src->value = NULL;
            break;
        case OPS_COPY_ASSIGN:
            if (dest->value == NULL) dest->value = (int*)malloc(sizeof(int));
            if (dest->value != NULL) *dest->value = *src->value;
            break;
        case OPS_MOVE_ASSIGN:
            mutable_src = (Box*)src;
            free(dest->value);
            dest->value = mutable_src->value;
            mutable_src->value = NULL;
            break;
    }
}

DSX_DECLARE_VECTOR(BoxVector, Box, box_ops)

int main(void) {
    BoxVector_Vector vec;
    Box item;

    item.value = (int*)malloc(sizeof(int));
    if (item.value == NULL) return 1;
    *item.value = 42;

    if (BoxVector_init(&vec, 0) != DSX_OK) {
        free(item.value);
        return 1;
    }

    BoxVector_push_back_move(&vec, &item);
    BoxVector_destroy(&vec);
    return 0;
}
```
