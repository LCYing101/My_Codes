# `dsx/bst.h`

## 总览

`dsx/bst.h` 使用 `DSX_DECLARE_BST` 为指定元素类型生成二叉搜索树。结点由树
操作动态分配，调用者在使用结束后调用生成的 `Prefix_destroy()` 释放整棵树。

```c
#include "dsx/bst.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_BST(Prefix, Type)` | 使用默认 `<` 比较生成二叉搜索树 |
| 宏 | `DSX_DECLARE_BST(Prefix, Type, cmp)` | 使用自定义小于比较生成二叉搜索树 |
| 生成结构体 | `Prefix_Node` | 二叉搜索树结点 |
| 生成函数 | `Prefix_insert()` | 插入元素 |
| 生成函数 | `Prefix_search()` | 查找元素 |
| 生成函数 | `Prefix_remove()` | 删除元素 |
| 生成函数 | `Prefix_preorder()` | 前序遍历 |
| 生成函数 | `Prefix_inorder()` | 中序遍历 |
| 生成函数 | `Prefix_postorder()` | 后序遍历 |
| 生成函数 | `Prefix_destroy()` | 释放整棵树 |

2 参数形式使用标准 `<` 运算符比较元素。3 参数形式使用 `cmp(a, b)` 作为
“小于”判断，两个值互不小于时视为相等。

## API 参考

### `DSX_DECLARE_BST(Prefix, Type)`

声明并定义一组以 `Prefix` 为前缀、保存 `Type` 值的二叉搜索树 API，使用
`a < b` 比较元素。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 结点保存的数据类型 |

返回值：宏本身无返回值；展开后会生成下列 API。

### `DSX_DECLARE_BST(Prefix, Type, cmp)`

使用自定义小于比较生成二叉搜索树。`cmp(a, b)` 返回非零表示 `a` 应排在 `b`
之前。

参数与 2 参数形式相同，额外的 `cmp` 参数为小于判断函数或宏。

### `Prefix_Node`

```c
typedef struct Prefix_Node {
    Type data;
    struct Prefix_Node* left;
    struct Prefix_Node* right;
} Prefix_Node;
```

二叉搜索树结点。`data` 为用户数据，`left` 和 `right` 为左右孩子。

### `Prefix_insert()`

```c
DsxStatus Prefix_insert(Prefix_Node** root, Type value);
```

插入元素。若 `*root == NULL`，会动态创建根结点。重复插入相等元素不会创建新
结点。

返回值：成功返回 `DSX_OK`；`root == NULL` 返回 `DSX_INVALID`；内存不足返回
`DSX_NOMEM`。

### `Prefix_search()`

```c
Prefix_Node* Prefix_search(Prefix_Node* root, Type value);
```

查找元素。找到时返回结点指针；未找到返回 `NULL`。

### `Prefix_remove()`

```c
DsxStatus Prefix_remove(Prefix_Node** root, Type value);
```

删除元素。删除有两个孩子的结点时，用右子树中的最小结点替换当前结点数据。

返回值：成功返回 `DSX_OK`；树为空或目标不存在返回 `DSX_NOT_FOUND`。

### `Prefix_preorder()` / `Prefix_inorder()` / `Prefix_postorder()`

```c
void Prefix_preorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
void Prefix_inorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
void Prefix_postorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
```

遍历树并对每个结点调用 `visit`。回调收到结点数据地址和用户上下文 `ctx`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Node* root);
```

递归释放整棵树。传入 `NULL` 时不做任何操作。

## 示例

### 保存整数并中序遍历

```c
#include "dsx/bst.h"

DSX_DECLARE_BST(IntBst, int)

int main(void) {
    IntBst_Node* root = 0;

    IntBst_insert(&root, 3);
    IntBst_insert(&root, 1);
    IntBst_insert(&root, 4);
    IntBst_destroy(root);
    return 0;
}
```
