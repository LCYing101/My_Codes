# `dsx/list.h`

## 总览

`dsx/list.h` 同时提供单向链表和双向链表。链表结点按需动态分配，适合频繁在已知结点附近插入或删除元素的场景。

```c
#include "dsx/list.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_FORWARD_LIST(Prefix, Type)` | 使用默认值语义生成单向链表 |
| 宏 | `DSX_DECLARE_FORWARD_LIST(Prefix, Type, ops)` | 使用自定义生命周期操作生成单向链表 |
| 宏 | `DSX_DECLARE_LIST(Prefix, Type)` | 使用默认值语义生成双向链表 |
| 宏 | `DSX_DECLARE_LIST(Prefix, Type, ops)` | 使用自定义生命周期操作生成双向链表 |
| 生成结构体 | `Prefix_ForwardList` / `Prefix_List` | 链表对象 |
| 生成结构体 | `Prefix_ForwardListNode` / `Prefix_ListNode` | 链表结点 |

注意：单向链表和双向链表会生成同名函数，例如 `Prefix_init()`。如果在同一作用域同时声明两种链表，应使用不同的 `Prefix`。

## 单向链表 API

### `DSX_DECLARE_FORWARD_LIST(Prefix, Type)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的单向链表 API，使用默认值语义。

参数：`Prefix` 是生成类型和函数名前缀；`Type` 是元素类型。

### `DSX_DECLARE_FORWARD_LIST(Prefix, Type, ops)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的单向链表 API，并在复制、移动和析构元素时调用 `ops`。

`ops` 形如 `void ops(DsxElementOp op, const Type* src, Type* dest)`。

### `Prefix_ForwardListNode`

```c
typedef struct Prefix_ForwardListNode {
    Type data;
    struct Prefix_ForwardListNode* next;
} Prefix_ForwardListNode;
```

单向链表结点。`data` 是元素，`next` 指向后继结点。结点由链表 API 分配和释放。

### `Prefix_ForwardList`

```c
typedef struct Prefix_ForwardList {
    Prefix_ForwardListNode* head;
    Prefix_ForwardListNode* tail;
    int size;
} Prefix_ForwardList;
```

单向链表对象。`head` 指向首结点，`tail` 指向尾结点，`size` 是元素个数。

### `Prefix_init()`（单向链表）

```c
DsxStatus Prefix_init(Prefix_ForwardList* list);
```

初始化空链表。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`。

### `Prefix_destroy()`（单向链表）

```c
void Prefix_destroy(Prefix_ForwardList* list);
```

析构所有元素并释放全部结点，然后把 `head`、`tail` 置为 `NULL`，`size` 置为 `0`。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`（单向链表）

```c
void Prefix_clear(Prefix_ForwardList* list);
```

清空链表并释放全部结点。和 `destroy()` 一样会把链表恢复为空表状态。

### `Prefix_empty()`（单向链表）

```c
int Prefix_empty(Prefix_ForwardList* list);
```

判断链表是否为空。`list == NULL` 时返回非零。

### `Prefix_size()`（单向链表）

```c
int Prefix_size(Prefix_ForwardList* list);
```

返回元素个数。`list == NULL` 时返回 `0`。

### `Prefix_front()`（单向链表）

```c
Type* Prefix_front(Prefix_ForwardList* list);
```

返回首元素的内部指针。链表为空或 `list == NULL` 时返回 `NULL`。

### `Prefix_back()`（单向链表）

```c
Type* Prefix_back(Prefix_ForwardList* list);
```

返回尾元素的内部指针。链表为空或 `list == NULL` 时返回 `NULL`。

### `Prefix_push_front()`（单向链表）

```c
DsxStatus Prefix_push_front(Prefix_ForwardList* list, Type value);
```

把 `value` 复制插入到表头。该函数是值类型便利接口。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_front_copy()`（单向链表）

```c
DsxStatus Prefix_push_front_copy(Prefix_ForwardList* list, const Type* value);
```

从 `value` 指向的源元素复制构造新结点，并插入到表头。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_front_move()`（单向链表）

```c
DsxStatus Prefix_push_front_move(Prefix_ForwardList* list, Type* value);
```

从 `value` 指向的源元素移动构造新结点，并插入到表头。移动后源元素仍必须可析构。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_back()`（单向链表）

```c
DsxStatus Prefix_push_back(Prefix_ForwardList* list, Type value);
```

把 `value` 复制插入到表尾。该函数是值类型便利接口。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_back_copy()`（单向链表）

```c
DsxStatus Prefix_push_back_copy(Prefix_ForwardList* list, const Type* value);
```

从 `value` 指向的源元素复制构造新结点，并插入到表尾。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_back_move()`（单向链表）

```c
DsxStatus Prefix_push_back_move(Prefix_ForwardList* list, Type* value);
```

从 `value` 指向的源元素移动构造新结点，并插入到表尾。移动后源元素仍必须可析构。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_pop_front()`（单向链表）

```c
DsxStatus Prefix_pop_front(Prefix_ForwardList* list, Type* out);
```

删除首结点。`out != NULL` 时把被删元素移动构造到 `out`；`out == NULL` 时只删除并析构元素。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`；链表为空返回 `DSX_EMPTY`。

### `Prefix_insert_after()`（单向链表）

```c
DsxStatus Prefix_insert_after(
    Prefix_ForwardList* list, Prefix_ForwardListNode* pos, Type value
);
```

把 `value` 复制插入到 `pos` 之后。`pos` 应是当前链表中的有效结点。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_after_copy()`（单向链表）

```c
DsxStatus Prefix_insert_after_copy(
    Prefix_ForwardList* list, Prefix_ForwardListNode* pos, const Type* value
);
```

从 `value` 指向的源元素复制构造新结点，并插入到 `pos` 之后。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_after_move()`（单向链表）

```c
DsxStatus Prefix_insert_after_move(
    Prefix_ForwardList* list, Prefix_ForwardListNode* pos, Type* value
);
```

从 `value` 指向的源元素移动构造新结点，并插入到 `pos` 之后。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_remove_after()`（单向链表）

```c
DsxStatus Prefix_remove_after(
    Prefix_ForwardList* list, Prefix_ForwardListNode* pos, Type* out
);
```

删除 `pos` 的后继结点。`out != NULL` 时把被删元素移动构造到 `out`；`out == NULL` 时只删除并析构元素。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `pos == NULL` 返回 `DSX_INVALID`；`pos` 没有后继结点返回 `DSX_NOT_FOUND`。

### `Prefix_find()`（单向链表）

```c
Prefix_ForwardListNode* Prefix_find(
    Prefix_ForwardList* list, int (*pred)(const Type*, void*), void* ctx
);
```

从头到尾查找第一个满足 `pred(&data, ctx)` 的结点。

返回值：找到时返回结点指针；未找到、`list == NULL` 或 `pred == NULL` 时返回 `NULL`。

### `Prefix_walk()`（单向链表）

```c
void Prefix_walk(
    Prefix_ForwardList* list, void (*visit)(Type*, void*), void* ctx
);
```

从头到尾访问每个元素，并调用 `visit(&data, ctx)`。`list == NULL` 或 `visit == NULL` 时不做任何操作。

## 双向链表 API

### `DSX_DECLARE_LIST(Prefix, Type)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的双向链表 API，使用默认值语义。

参数：`Prefix` 是生成类型和函数名前缀；`Type` 是元素类型。

### `DSX_DECLARE_LIST(Prefix, Type, ops)`

生成一组以 `Prefix` 为前缀、保存 `Type` 元素的双向链表 API，并在复制、移动和析构元素时调用 `ops`。

`ops` 形如 `void ops(DsxElementOp op, const Type* src, Type* dest)`。

### `Prefix_ListNode`

```c
typedef struct Prefix_ListNode {
    Type data;
    struct Prefix_ListNode* prev;
    struct Prefix_ListNode* next;
} Prefix_ListNode;
```

双向链表结点。`prev` 指向前驱结点，`next` 指向后继结点。

### `Prefix_List`

```c
typedef struct Prefix_List {
    Prefix_ListNode* head;
    Prefix_ListNode* tail;
    int size;
} Prefix_List;
```

双向链表对象。`head` 指向首结点，`tail` 指向尾结点，`size` 是元素个数。

### `Prefix_init()`（双向链表）

```c
DsxStatus Prefix_init(Prefix_List* list);
```

初始化空链表。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`。

### `Prefix_destroy()`（双向链表）

```c
void Prefix_destroy(Prefix_List* list);
```

析构所有元素并释放全部结点，然后把 `head`、`tail` 置为 `NULL`，`size` 置为 `0`。传入 `NULL` 时不做任何操作。

### `Prefix_clear()`（双向链表）

```c
void Prefix_clear(Prefix_List* list);
```

清空链表并释放全部结点。和 `destroy()` 一样会把链表恢复为空表状态。

### `Prefix_empty()`（双向链表）

```c
int Prefix_empty(Prefix_List* list);
```

判断链表是否为空。`list == NULL` 时返回非零。

### `Prefix_size()`（双向链表）

```c
int Prefix_size(Prefix_List* list);
```

返回元素个数。`list == NULL` 时返回 `0`。

### `Prefix_front()`（双向链表）

```c
Type* Prefix_front(Prefix_List* list);
```

返回首元素的内部指针。链表为空或 `list == NULL` 时返回 `NULL`。

### `Prefix_back()`（双向链表）

```c
Type* Prefix_back(Prefix_List* list);
```

返回尾元素的内部指针。链表为空或 `list == NULL` 时返回 `NULL`。

### `Prefix_push_front()`（双向链表）

```c
DsxStatus Prefix_push_front(Prefix_List* list, Type value);
```

把 `value` 复制插入到表头。返回值语义同单向链表的 `Prefix_push_front()`。

### `Prefix_push_front_copy()`（双向链表）

```c
DsxStatus Prefix_push_front_copy(Prefix_List* list, const Type* value);
```

从 `value` 指向的源元素复制构造新结点，并插入到表头。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_front_move()`（双向链表）

```c
DsxStatus Prefix_push_front_move(Prefix_List* list, Type* value);
```

从 `value` 指向的源元素移动构造新结点，并插入到表头。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_back()`（双向链表）

```c
DsxStatus Prefix_push_back(Prefix_List* list, Type value);
```

把 `value` 复制插入到表尾。返回值语义同单向链表的 `Prefix_push_back()`。

### `Prefix_push_back_copy()`（双向链表）

```c
DsxStatus Prefix_push_back_copy(Prefix_List* list, const Type* value);
```

从 `value` 指向的源元素复制构造新结点，并插入到表尾。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_push_back_move()`（双向链表）

```c
DsxStatus Prefix_push_back_move(Prefix_List* list, Type* value);
```

从 `value` 指向的源元素移动构造新结点，并插入到表尾。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `value == NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_pop_front()`（双向链表）

```c
DsxStatus Prefix_pop_front(Prefix_List* list, Type* out);
```

删除首结点。`out != NULL` 时把被删元素移动构造到 `out`；`out == NULL` 时只删除并析构元素。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`；链表为空返回 `DSX_EMPTY`。

### `Prefix_pop_back()`（双向链表）

```c
DsxStatus Prefix_pop_back(Prefix_List* list, Type* out);
```

删除尾结点。`out != NULL` 时把被删元素移动构造到 `out`；`out == NULL` 时只删除并析构元素。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`；链表为空返回 `DSX_EMPTY`。

### `Prefix_insert_before()`（双向链表）

```c
DsxStatus Prefix_insert_before(Prefix_List* list, Prefix_ListNode* pos, Type value);
```

把 `value` 复制插入到 `pos` 之前。`pos` 应是当前链表中的有效结点。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_before_copy()`（双向链表）

```c
DsxStatus Prefix_insert_before_copy(
    Prefix_List* list, Prefix_ListNode* pos, const Type* value
);
```

从 `value` 指向的源元素复制构造新结点，并插入到 `pos` 之前。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_before_move()`（双向链表）

```c
DsxStatus Prefix_insert_before_move(
    Prefix_List* list, Prefix_ListNode* pos, Type* value
);
```

从 `value` 指向的源元素移动构造新结点，并插入到 `pos` 之前。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_after()`（双向链表）

```c
DsxStatus Prefix_insert_after(Prefix_List* list, Prefix_ListNode* pos, Type value);
```

把 `value` 复制插入到 `pos` 之后。`pos` 应是当前链表中的有效结点。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_after_copy()`（双向链表）

```c
DsxStatus Prefix_insert_after_copy(
    Prefix_List* list, Prefix_ListNode* pos, const Type* value
);
```

从 `value` 指向的源元素复制构造新结点，并插入到 `pos` 之后。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_insert_after_move()`（双向链表）

```c
DsxStatus Prefix_insert_after_move(
    Prefix_List* list, Prefix_ListNode* pos, Type* value
);
```

从 `value` 指向的源元素移动构造新结点，并插入到 `pos` 之后。

返回值：成功返回 `DSX_OK`；`list`、`pos` 或 `value` 为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_remove()`（双向链表）

```c
DsxStatus Prefix_remove(Prefix_List* list, Prefix_ListNode* node, Type* out);
```

删除指定结点。`out != NULL` 时把被删元素移动构造到 `out`；`out == NULL` 时只删除并析构元素。

返回值：成功返回 `DSX_OK`；`list == NULL` 或 `node == NULL` 返回 `DSX_INVALID`。

### `Prefix_find()`（双向链表）

```c
Prefix_ListNode* Prefix_find(
    Prefix_List* list, int (*pred)(const Type*, void*), void* ctx
);
```

从头到尾查找第一个满足 `pred(&data, ctx)` 的结点。

返回值：找到时返回结点指针；未找到、`list == NULL` 或 `pred == NULL` 时返回 `NULL`。

### `Prefix_walk()`（双向链表）

```c
void Prefix_walk(Prefix_List* list, void (*visit)(Type*, void*), void* ctx);
```

从头到尾访问每个元素，并调用 `visit(&data, ctx)`。`list == NULL` 或 `visit == NULL` 时不做任何操作。

### `Prefix_walk_reverse()`（双向链表）

```c
void Prefix_walk_reverse(
    Prefix_List* list, void (*visit)(Type*, void*), void* ctx
);
```

从尾到头访问每个元素，并调用 `visit(&data, ctx)`。`list == NULL` 或 `visit == NULL` 时不做任何操作。

## 示例

```c
#include "dsx/list.h"

DSX_DECLARE_FORWARD_LIST(IntFList, int)
DSX_DECLARE_LIST(IntList, int)

int main(void) {
    IntFList_ForwardList flist;
    IntList_List list;

    IntFList_init(&flist);
    IntFList_push_back(&flist, 1);
    IntFList_destroy(&flist);

    IntList_init(&list);
    IntList_push_front(&list, 2);
    IntList_destroy(&list);
    return 0;
}
```
