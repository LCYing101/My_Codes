# `dsx/huffman.h`

## 总览

`dsx/huffman.h` 使用 `DSX_DECLARE_HUFFMAN` 为指定权值类型生成 Huffman 树构建
和带权路径长度计算函数。构建过程中所有结点和临时森林数组都动态分配。

```c
#include "dsx/huffman.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_HUFFMAN(Prefix, WeightType)` | 使用默认 `<` 比较生成 Huffman 树 |
| 宏 | `DSX_DECLARE_HUFFMAN(Prefix, WeightType, cmp)` | 使用自定义小于比较生成 Huffman 树 |
| 生成结构体 | `Prefix_Node` | Huffman 树结点 |
| 生成函数 | `Prefix_build()` | 根据权值数组构建 Huffman 树 |
| 生成函数 | `Prefix_weighted_path_length()` | 计算带权路径长度 |
| 生成函数 | `Prefix_destroy()` | 释放 Huffman 树 |

2 参数形式使用标准 `<` 运算符选择较小权值。3 参数形式使用 `cmp(a, b)` 作为
“小于”判断。`WeightType` 还需要支持加法 `+` 和乘以深度整数。

## API 参考

### `DSX_DECLARE_HUFFMAN(Prefix, WeightType)`

声明并定义一组以 `Prefix` 为前缀、使用 `WeightType` 权值的 Huffman 树 API，
使用 `a < b` 选择较小权值。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `WeightType` | 权值类型 |

返回值：宏本身无返回值；展开后会生成下列 API。

### `DSX_DECLARE_HUFFMAN(Prefix, WeightType, cmp)`

使用自定义小于比较生成 Huffman 树。`cmp(a, b)` 返回非零表示 `a` 小于 `b`。

参数与 2 参数形式相同，额外的 `cmp` 参数为小于判断函数或宏。

### `Prefix_Node`

```c
typedef struct Prefix_Node {
    WeightType weight;
    struct Prefix_Node* left;
    struct Prefix_Node* right;
} Prefix_Node;
```

Huffman 树结点。叶子结点保存原始权值；内部结点权值为左右子树权值之和。

### `Prefix_build()`

```c
Prefix_Node* Prefix_build(const WeightType weights[], int n);
```

根据 `n` 个权值构建 Huffman 树。每轮取当前森林中两个权值最小的树合并。

返回值：成功返回根结点；`weights == NULL`、`n <= 0` 或内存不足返回 `NULL`。
内存不足时会释放已创建的结点。

### `Prefix_weighted_path_length()`

```c
WeightType Prefix_weighted_path_length(Prefix_Node* root);
```

计算 Huffman 树的带权路径长度。叶子权值乘以深度后求和，根深度为 `0`。

返回值：返回带权路径长度；`root == NULL` 时返回 `0`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Node* root);
```

递归释放 Huffman 树。传入 `NULL` 时不做任何操作。

## 示例

### 构建 Huffman 树并计算 WPL

```c
#include "dsx/huffman.h"

DSX_DECLARE_HUFFMAN(IntHuff, int)

int main(void) {
    int weights[] = {7, 5, 2, 4};
    IntHuff_Node* root = IntHuff_build(weights, 4);
    int wpl;

    if (root == 0) {
        return 1;
    }

    wpl = IntHuff_weighted_path_length(root);
    IntHuff_destroy(root);
    return wpl == 35 ? 0 : 1;
}
```
