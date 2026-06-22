# `dsx/hashmap.h`

## 总览

`dsx/hashmap.h` 提供宏生成的动态 HashMap 和 HashSet。表内部使用开放寻址和
Swiss-table 风格控制字节，控制字节保存空槽、删除标记和 7 位 Hash 指纹，用于
减少不必要的相等比较。

```c
#include "dsx/hashmap.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 函数 | `dsx_hash_cstr31()` | 使用乘数 31 的字符串 Hash，不取模 |
| 函数 | `dsx_hash_cstr_shift5()` | 使用左移 5 位累加的字符串 Hash，不取模 |
| 函数 | `dsx_hash_int()` | `int` Hash |
| 函数 | `dsx_hash_uint()` | `unsigned int` Hash |
| 函数 | `dsx_hash_string31()` | 兼容旧用法的取模字符串 Hash |
| 函数 | `dsx_hash_string_shift5()` | 兼容旧用法的取模字符串 Hash |
| 宏 | `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash)` | 使用默认相等判断生成 HashMap |
| 宏 | `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash, equal)` | 使用自定义相等判断生成 HashMap |
| 宏 | `DSX_DECLARE_HASHSET(Prefix, Type, hash)` | 使用默认相等判断生成 HashSet |
| 宏 | `DSX_DECLARE_HASHSET_WITH_EQUAL(Prefix, Type, hash, equal)` | 使用自定义相等判断生成 HashSet |
| 生成结构体 | `Prefix_Entry` | HashMap 槽位数据 |
| 生成结构体 | `Prefix_Map` | HashMap 对象 |
| 生成结构体 | `Prefix_Node` | HashSet 槽位数据 |
| 生成结构体 | `Prefix_Table` | HashSet 对象 |

`hash(key)` 应返回不取模的 `unsigned int` Hash 值。4 参数形式默认使用
`a == b` 作为相等判断；结构体等聚合键应使用带 `equal(a, b)` 的 5 参数形式。

## API 参考

### `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash)`

生成一个存储键值对的 HashMap，使用 `a == b` 判断键是否相等。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `KeyType` | 键类型 |
| `ValueType` | 值类型 |
| `hash` | Hash 函数，调用形式为 `hash(key)` |

返回值：宏本身无返回值；展开后会生成下列 HashMap API。

### `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash, equal)`

生成一个存储键值对的 HashMap，使用自定义 `equal(a, b)` 判断键是否相等。

参数与 4 参数形式相同，额外的 `equal` 参数为相等判断函数或宏。

### `Prefix_Entry`

```c
typedef struct Prefix_Entry {
    KeyType key;
    ValueType value;
} Prefix_Entry;
```

HashMap 的槽位数据，保存一个键值对。

### `Prefix_Map`

```c
typedef struct Prefix_Map {
    Prefix_Entry* entries;
    unsigned char* ctrl;
    unsigned int capacity;
    unsigned int size;
    unsigned int deleted;
} Prefix_Map;
```

HashMap 对象。`entries` 和 `ctrl` 由表自己动态分配；`capacity` 为槽位数，
`size` 为有效元素数，`deleted` 为删除标记数。

### `Prefix_init()`（HashMap）

```c
DsxStatus Prefix_init(Prefix_Map* map, unsigned int initial_capacity);
```

初始化 HashMap 并分配内部数组。容量会向上取到 2 的幂，最小为 8。

返回值：成功返回 `DSX_OK`；`map == NULL` 返回 `DSX_INVALID`；内存不足返回
`DSX_NOMEM`。

### `Prefix_clear()`（HashMap）

```c
void Prefix_clear(Prefix_Map* map);
```

清空 HashMap 内容但保留已分配容量。参数无效时不做任何操作。

### `Prefix_destroy()`（HashMap）

```c
void Prefix_destroy(Prefix_Map* map);
```

释放 HashMap 内部数组，并将字段置零。参数为 `NULL` 时不做任何操作。

### `Prefix_put()`

```c
DsxStatus Prefix_put(Prefix_Map* map, KeyType key, ValueType value);
```

插入或覆盖键值对。容量不足时自动扩容并重建表。

返回值：成功返回 `DSX_OK`；表未初始化或参数无效返回 `DSX_INVALID`；内存不足
返回 `DSX_NOMEM`。

### `Prefix_insert()`

```c
DsxStatus Prefix_insert(Prefix_Map* map, KeyType key, ValueType value);
```

仅插入新键。若键已存在，保留旧值并返回 `DSX_OK`。

### `Prefix_get()`

```c
ValueType* Prefix_get(Prefix_Map* map, KeyType key);
```

查找键对应的值。找到时返回表内值指针；未找到或表无效时返回 `NULL`。

### `Prefix_contains()`

```c
int Prefix_contains(Prefix_Map* map, KeyType key);
```

判断键是否存在。存在返回非零，否则返回 `0`。

### `Prefix_remove()`

```c
DsxStatus Prefix_remove(Prefix_Map* map, KeyType key);
```

删除指定键。

返回值：删除成功返回 `DSX_OK`；表无效返回 `DSX_INVALID`；键不存在返回
`DSX_NOT_FOUND`。

### `Prefix_size()` / `Prefix_capacity()`

```c
unsigned int Prefix_size(Prefix_Map* map);
unsigned int Prefix_capacity(Prefix_Map* map);
```

分别返回有效元素数和当前容量。参数为 `NULL` 时返回 `0`。

### `DSX_DECLARE_HASHSET(Prefix, Type, hash)`

生成只存储值的 HashSet，使用 `a == b` 判断值是否相等。

### `DSX_DECLARE_HASHSET_WITH_EQUAL(Prefix, Type, hash, equal)`

生成只存储值的 HashSet，使用自定义 `equal(a, b)` 判断值是否相等。

生成函数：

```c
DsxStatus Prefix_init(Prefix_Table* table, unsigned int initial_capacity);
void Prefix_clear(Prefix_Table* table);
void Prefix_destroy(Prefix_Table* table);
DsxStatus Prefix_insert(Prefix_Table* table, Type value);
Prefix_Node* Prefix_find(Prefix_Table* table, Type value);
DsxStatus Prefix_remove(Prefix_Table* table, Type value);
```

HashSet 的返回值语义与 HashMap 对应操作一致。`Prefix_find()` 找到时返回槽位
指针，未找到或表无效时返回 `NULL`。

## 示例

### 整数到整数的 HashMap

```c
#include "dsx/hashmap.h"

static inline unsigned int int_hash_value(int value) {
    return dsx_hash_int(value);
}

DSX_DECLARE_HASHMAP(IntMap, int, int, int_hash_value)

int main(void) {
    IntMap_Map map;

    if (IntMap_init(&map, 16) != DSX_OK) {
        return 1;
    }

    IntMap_put(&map, 42, 7);
    IntMap_destroy(&map);
    return 0;
}
```

### 使用自定义相等判断

```c
#include "dsx/hashmap.h"

static inline unsigned int int_hash_value(int value) {
    return dsx_hash_int(value);
}

static inline int int_equal(int a, int b) {
    return a == b;
}

DSX_DECLARE_HASHMAP(IntMap, int, int, int_hash_value, int_equal)

int main(void) {
    IntMap_Map map;

    IntMap_init(&map, 8);
    IntMap_put(&map, 10, 100);
    IntMap_destroy(&map);
    return 0;
}
```
