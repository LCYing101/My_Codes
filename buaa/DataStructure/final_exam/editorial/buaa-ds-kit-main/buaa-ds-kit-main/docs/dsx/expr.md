# `dsx/expr.h`

## 总览

`dsx/expr.h` 提供表达式树的构造、访问、遍历、整数求值和释放函数。它支持从中缀、前缀、后缀表达式字符串构造二叉表达式树。

```c
#include "dsx/expr.h"
```

支持的 token：

| 类型 | 形式 | 示例 |
| --- | --- | --- |
| 整数 | 连续数字 | `123` |
| 标识符 | 字母或 `_` 开头，后续可含字母、数字、`_` | `x`, `_tmp1` |
| 运算符 | 单字符二元运算符 | `+`, `-`, `*`, `/`, `^` |
| 括号 | 仅用于中缀表达式 | `(`, `)` |

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 枚举 | `DsxExprWalkOrder` | 表达式树遍历顺序 |
| 结构体 | `DsxExprNode` | 表达式树结点 |
| 类型 | `DsxExprVisit` | 遍历回调函数类型 |
| 函数 | `dsx_expr_node_is_operator()` | 判断结点是否为运算符 |
| 函数 | `dsx_expr_node_token()` | 取得结点 token |
| 函数 | `dsx_expr_node_left()` | 取得左孩子 |
| 函数 | `dsx_expr_node_right()` | 取得右孩子 |
| 函数 | `dsx_expr_tree_from_suffix()` | 从后缀表达式构造树 |
| 函数 | `dsx_expr_tree_from_prefix()` | 从前缀表达式构造树 |
| 函数 | `dsx_expr_tree_from_infix()` | 从中缀表达式构造树 |
| 函数 | `dsx_expr_tree_eval_int()` | 按整数表达式求值 |
| 函数 | `dsx_expr_tree_walk()` | 遍历表达式树 |
| 函数 | `dsx_expr_tree_destroy()` | 释放表达式树 |

## API 参考

### `DsxExprWalkOrder`

```c
typedef enum DsxExprWalkOrder {
    DSX_EXPR_PREORDER = 0,
    DSX_EXPR_INORDER,
    DSX_EXPR_POSTORDER
} DsxExprWalkOrder;
```

指定 `dsx_expr_tree_walk()` 的遍历顺序。

| 枚举值 | 说明 |
| --- | --- |
| `DSX_EXPR_PREORDER` | 前序遍历：先访问当前结点，再访问左子树、右子树 |
| `DSX_EXPR_INORDER` | 中序遍历：先访问左子树，再访问当前结点、右子树 |
| `DSX_EXPR_POSTORDER` | 后序遍历：先访问左子树、右子树，再访问当前结点 |

### `DsxExprNode`

```c
typedef struct DsxExprNode {
    char* token;
    struct DsxExprNode* left;
    struct DsxExprNode* right;
} DsxExprNode;
```

表达式树结点。`token` 保存操作数或运算符字符串；`left`、`right` 分别为左右孩子。运算符结点通常有两个孩子，操作数结点通常没有孩子。

用户可以读取字段，但更推荐通过 `dsx_expr_node_token()`、`dsx_expr_node_left()` 和 `dsx_expr_node_right()` 访问。由构造函数创建的树必须用 `dsx_expr_tree_destroy()` 释放。

### `DsxExprVisit`

```c
typedef void (*DsxExprVisit)(
    const DsxExprNode* node,
    const DsxExprNode* left,
    const DsxExprNode* right,
    int depth,
    void* ctx
);
```

表达式树遍历回调。

参数：

| 参数 | 说明 |
| --- | --- |
| `node` | 当前访问的结点 |
| `left` | 当前结点左孩子 |
| `right` | 当前结点右孩子 |
| `depth` | 当前深度，根结点为 `0` |
| `ctx` | 用户自定义上下文指针 |

返回值：无。

### `dsx_expr_node_is_operator()`

```c
int dsx_expr_node_is_operator(const DsxExprNode* node);
```

判断结点 token 是否为 `+`、`-`、`*`、`/`、`^` 中的单字符运算符。

参数：`node` 为待判断结点。

返回值：是运算符结点返回 `1`，否则返回 `0`；`node == NULL` 时返回 `0`。

### `dsx_expr_node_token()`

```c
const char* dsx_expr_node_token(const DsxExprNode* node);
```

取得结点保存的 token 字符串。

参数：`node` 为目标结点。

返回值：`node` 有效时返回 token 指针；`node == NULL` 时返回 `NULL`。

### `dsx_expr_node_left()`

```c
const DsxExprNode* dsx_expr_node_left(const DsxExprNode* node);
```

取得左孩子。

参数：`node` 为目标结点。

返回值：有左孩子时返回其指针；无左孩子或 `node == NULL` 时返回 `NULL`。

### `dsx_expr_node_right()`

```c
const DsxExprNode* dsx_expr_node_right(const DsxExprNode* node);
```

取得右孩子。

参数：`node` 为目标结点。

返回值：有右孩子时返回其指针；无右孩子或 `node == NULL` 时返回 `NULL`。

### `dsx_expr_tree_from_suffix()`

```c
DsxStatus dsx_expr_tree_from_suffix(
    const char* expr,
    DsxExprNode** out
);
```

从后缀表达式构造表达式树，例如 `"1 2 3 * +"`。

参数：`expr` 为输入表达式字符串，`out` 接收根结点指针。函数开始时会把 `*out` 置为 `NULL`。

返回值：成功返回 `DSX_OK`；参数为空、token 非法或表达式结构错误返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_expr_tree_from_prefix()`

```c
DsxStatus dsx_expr_tree_from_prefix(
    const char* expr,
    DsxExprNode** out
);
```

从前缀表达式构造表达式树，例如 `"+ 1 * 2 3"`。

参数：`expr` 为输入表达式字符串，`out` 接收根结点指针。函数开始时会把 `*out` 置为 `NULL`。

返回值：成功返回 `DSX_OK`；参数为空、token 非法、表达式不完整或存在多余 token 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_expr_tree_from_infix()`

```c
DsxStatus dsx_expr_tree_from_infix(
    const char* expr,
    DsxExprNode** out
);
```

从中缀表达式构造表达式树，例如 `"1 + 2 * (3 + 4)"`。运算符优先级为 `^` 高于 `*` / `/`，高于 `+` / `-`；`^` 为右结合，其余二元运算符按左结合处理。

参数：`expr` 为输入表达式字符串，`out` 接收根结点指针。函数开始时会把 `*out` 置为 `NULL`。

返回值：成功返回 `DSX_OK`；参数为空、token 非法、括号不匹配或表达式结构错误返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_expr_tree_eval_int()`

```c
DsxStatus dsx_expr_tree_eval_int(
    const DsxExprNode* root,
    int* out
);
```

按整数表达式递归求值。

参数：`root` 为表达式树根结点，`out` 接收计算结果。

返回值：成功返回 `DSX_OK`；参数为空、叶子 token 不是整数、除数为 `0`、指数为负数或遇到未知运算符返回 `DSX_INVALID`。

注意：表达式树可以包含标识符，但包含标识符的树不能用该函数求值。

### `dsx_expr_tree_walk()`

```c
void dsx_expr_tree_walk(
    const DsxExprNode* root,
    DsxExprWalkOrder order,
    DsxExprVisit visit,
    void* ctx
);
```

按指定顺序遍历表达式树，并对每个结点调用 `visit`。

参数：`root` 为根结点，`order` 为遍历顺序，`visit` 为回调函数，`ctx` 为用户上下文。

返回值：无。`root == NULL` 或 `visit == NULL` 时直接返回。

### `dsx_expr_tree_destroy()`

```c
void dsx_expr_tree_destroy(DsxExprNode* root);
```

递归释放表达式树的所有结点和 token 字符串。

参数：`root` 为根结点；传入 `NULL` 时不做任何操作。

返回值：无。

## 示例

### 从中缀表达式求值

```c
#include <stdio.h>
#include "dsx/expr.h"

int main(void) {
    DsxExprNode* root = NULL;
    int value;

    if (dsx_expr_tree_from_infix("1 + 2 * 3", &root) != DSX_OK) {
        return 1;
    }

    if (dsx_expr_tree_eval_int(root, &value) == DSX_OK) {
        printf("%d\n", value);
    }

    dsx_expr_tree_destroy(root);
    return 0;
}
```

### 遍历表达式树

```c
#include <stdio.h>
#include "dsx/expr.h"

static void print_node(
    const DsxExprNode* node,
    const DsxExprNode* left,
    const DsxExprNode* right,
    int depth,
    void* ctx
) {
    (void)left;
    (void)right;
    (void)ctx;
    printf("%*s%s\n", depth * 2, "", dsx_expr_node_token(node));
}

int main(void) {
    DsxExprNode* root = NULL;

    if (dsx_expr_tree_from_prefix("+ 1 * 2 3", &root) == DSX_OK) {
        dsx_expr_tree_walk(root, DSX_EXPR_PREORDER, print_node, NULL);
    }

    dsx_expr_tree_destroy(root);
    return 0;
}
```

### 构造含变量的表达式树

```c
#include "dsx/expr.h"

int main(void) {
    DsxExprNode* root = NULL;

    if (dsx_expr_tree_from_infix("a + b * c", &root) == DSX_OK) {
        const char* token = dsx_expr_node_token(root);
        (void)token;
    }

    dsx_expr_tree_destroy(root);
    return 0;
}
```
