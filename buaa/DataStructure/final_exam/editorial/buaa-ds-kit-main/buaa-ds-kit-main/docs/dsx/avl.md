# `dsx/avl.h`

## 总览

`dsx/avl.h` 使用 `DSX_DECLARE_AVL` 为指定元素类型生成 AVL 树。AVL 树在插入
和删除后自动旋转，使左右子树高度差保持在允许范围内。

```c
#include "dsx/avl.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_AVL(Prefix, Type)` | 使用默认 `<` 比较生成 AVL 树 |
| 宏 | `DSX_DECLARE_AVL(Prefix, Type, cmp)` | 使用自定义小于比较生成 AVL 树 |
| 生成结构体 | `Prefix_Node` | AVL 树结点 |
| 生成函数 | `Prefix_insert()` | 插入元素并维持平衡 |
| 生成函数 | `Prefix_search()` | 查找元素 |
| 生成函数 | `Prefix_remove()` | 删除元素并维持平衡 |
| 生成函数 | `Prefix_preorder()` | 前序遍历 |
| 生成函数 | `Prefix_inorder()` | 中序遍历 |
| 生成函数 | `Prefix_postorder()` | 后序遍历 |
| 生成函数 | `Prefix_destroy()` | 释放整棵树 |

2 参数形式使用标准 `<` 运算符比较元素。3 参数形式使用 `cmp(a, b)` 作为
“小于”判断，两个值互不小于时视为相等。

## API 参考

### `DSX_DECLARE_AVL(Prefix, Type)`

声明并定义一组以 `Prefix` 为前缀、保存 `Type` 值的 AVL 树 API，使用
`a < b` 比较元素。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `Type` | 结点保存的数据类型 |

返回值：宏本身无返回值；展开后会生成下列 API。

### `DSX_DECLARE_AVL(Prefix, Type, cmp)`

使用自定义小于比较生成 AVL 树。`cmp(a, b)` 返回非零表示 `a` 应排在 `b`
之前。

参数与 2 参数形式相同，额外的 `cmp` 参数为小于判断函数或宏。

### `Prefix_Node`

```c
typedef struct Prefix_Node {
    Type data;
    int height;
    struct Prefix_Node* left;
    struct Prefix_Node* right;
} Prefix_Node;
```

AVL 树结点。`height` 保存当前子树高度。

### `Prefix_insert()`

```c
DsxStatus Prefix_insert(Prefix_Node** root, Type value);
```

插入元素并在需要时旋转恢复平衡。重复插入相等元素不会创建新结点。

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

删除元素并在需要时旋转恢复平衡。

返回值：成功返回 `DSX_OK`；树为空或目标不存在返回 `DSX_NOT_FOUND`。

### 遍历函数

```c
void Prefix_preorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
void Prefix_inorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
void Prefix_postorder(Prefix_Node* root, void (*visit)(Type*, void*), void* ctx);
```

遍历树并对每个结点调用 `visit`。中序遍历按比较规则访问元素。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Node* root);
```

递归释放整棵树。传入 `NULL` 时不做任何操作。

## 示例

### 维护有序整数集合

```c
#include "dsx/avl.h"

DSX_DECLARE_AVL(IntAvl, int)

int main(void) {
    IntAvl_Node* root = 0;

    IntAvl_insert(&root, 1);
    IntAvl_insert(&root, 2);
    IntAvl_insert(&root, 3);
    IntAvl_destroy(root);
    return 0;
}
```
