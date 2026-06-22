# `dsx/trie.h`

## 总览

`dsx/trie.h` 使用 `DSX_DECLARE_TRIE` 为指定字符集生成动态分配的 Trie。每个
结点保存一个动态分配的孩子指针数组，并提供访问孩子和路径结点的辅助函数。

```c
#include "dsx/trie.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_TRIE(Prefix, ALPHABET_SIZE, map_char)` | 生成 Trie 类型和函数 |
| 生成结构体 | `Prefix_Node` | Trie 结点 |
| 生成函数 | `Prefix_create()` | 创建 Trie 结点 |
| 生成函数 | `Prefix_destroy()` | 释放 Trie |
| 生成函数 | `Prefix_insert()` | 插入单词 |
| 生成函数 | `Prefix_search()` | 查找完整单词 |
| 生成函数 | `Prefix_starts_with()` | 查找前缀 |
| 生成函数 | `Prefix_child()` | 访问指定下标的孩子 |
| 生成函数 | `Prefix_child_count()` | 取得孩子槽位数 |
| 生成函数 | `Prefix_is_word()` | 判断结点是否为完整单词结尾 |
| 生成函数 | `Prefix_walk()` | 沿字符串路径取得对应结点 |

`map_char(ch)` 应把合法字符映射到 `[0, ALPHABET_SIZE - 1]`，非法字符返回负数
或越界值。

## API 参考

### `DSX_DECLARE_TRIE(Prefix, ALPHABET_SIZE, map_char)`

声明并定义一个固定字符集大小的 Trie。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `ALPHABET_SIZE` | 每个结点的孩子槽位数 |
| `map_char` | 字符映射函数，调用形式为 `map_char(ch)` |

返回值：宏本身无返回值；展开后会生成下列 API。

### `Prefix_Node`

```c
typedef struct Prefix_Node {
    char is_word;
    struct Prefix_Node** child;
    int child_count;
} Prefix_Node;
```

Trie 结点。`is_word` 标记从根到该结点是否构成完整单词；`child` 指向动态分配
的孩子指针数组；`child_count` 为孩子槽位数。

### `Prefix_create()`

```c
Prefix_Node* Prefix_create(void);
```

创建一个 Trie 结点，通常用作根结点。

返回值：成功返回新结点指针；内存不足返回 `NULL`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Node* root);
```

递归释放 Trie。传入 `NULL` 时不做任何操作。

### `Prefix_insert()`

```c
DsxStatus Prefix_insert(Prefix_Node* root, const char* word);
```

插入一个以 `'\0'` 结尾的单词。插入过程中缺失的结点会动态创建。

返回值：成功返回 `DSX_OK`；参数为空或字符非法返回 `DSX_INVALID`；内存不足
返回 `DSX_NOMEM`。

### `Prefix_search()`

```c
int Prefix_search(Prefix_Node* root, const char* word);
```

查找完整单词是否存在。存在返回非零；不存在、参数为空或字符非法返回 `0`。

### `Prefix_starts_with()`

```c
int Prefix_starts_with(Prefix_Node* root, const char* prefix);
```

查找是否存在指定前缀路径。存在返回非零；不存在、参数为空或字符非法返回 `0`。

### `Prefix_child()`

```c
Prefix_Node* Prefix_child(Prefix_Node* node, int index);
```

返回 `index` 对应的孩子结点。结点为空或下标越界时返回 `NULL`。

### `Prefix_child_count()`

```c
int Prefix_child_count(Prefix_Node* node);
```

返回结点的孩子槽位数。结点为空时返回 `0`。

### `Prefix_is_word()`

```c
int Prefix_is_word(Prefix_Node* node);
```

判断结点是否为完整单词结尾。是则返回非零；结点为空或不是单词结尾时返回 `0`。

### `Prefix_walk()`

```c
DsxStatus Prefix_walk(Prefix_Node* root, const char* text, Prefix_Node** out);
```

沿 `text` 路径向下查找，并把最终结点写入 `out`。

返回值：

| 返回值 | 说明 |
| --- | --- |
| `DSX_OK` | 路径存在，`*out` 为目标结点 |
| `DSX_NOT_FOUND` | 路径不存在，`*out` 被置为 `NULL` |
| `DSX_INVALID` | 参数为空或字符非法 |

## 示例

### 小写英文 Trie

```c
#include "dsx/trie.h"

static inline int lower_index(char c) {
    return c >= 'a' && c <= 'z' ? c - 'a' : -1;
}

DSX_DECLARE_TRIE(WordTrie, 26, lower_index)

int main(void) {
    WordTrie_Node* root = WordTrie_create();

    if (root == 0) {
        return 1;
    }

    WordTrie_insert(root, "data");
    WordTrie_search(root, "data");
    WordTrie_destroy(root);
    return 0;
}
```
