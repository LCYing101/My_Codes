# `dsx/strutils.h`

## 总览

`dsx/strutils.h` 提供自动扩容的字符串类型 `DsxString` 和字符串列表 `DsxStringList`。它封装了常见的 C 字符串操作，包括创建、释放、追加、截取、查找、分割、格式化输出和格式化读取。

```c
#include "dsx/strutils.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 结构体 | `DsxString` | 可变长度、以 `'\0'` 结尾的字符串 |
| 结构体 | `DsxStringList` | `DsxString` 动态数组，主要用于分割结果 |
| 函数 | `dsx_string_init()` | 初始化为空字符串 |
| 函数 | `dsx_string_from_cstr()` | 从 C 字符串创建 |
| 函数 | `dsx_string_from_n()` | 从指定长度的字符区间创建 |
| 函数 | `dsx_string_free()` | 释放字符串 |
| 函数 | `dsx_string_c_str()` | 取得只读 C 字符串指针 |
| 函数 | `dsx_string_size()` | 取得字符数 |
| 函数 | `dsx_string_empty()` | 判断是否为空 |
| 函数 | `dsx_string_clear()` | 清空内容但保留容量 |
| 函数 | `dsx_string_reserve()` | 预留容量 |
| 函数 | `dsx_string_at()` | 读取指定下标字符 |
| 函数 | `dsx_string_set()` | 修改指定下标字符 |
| 函数 | `dsx_string_push_back()` | 在末尾追加一个字符 |
| 函数 | `dsx_string_pop_back()` | 弹出末尾字符 |
| 函数 | `dsx_string_assign_cstr()` | 用 C 字符串替换内容 |
| 函数 | `dsx_string_append_cstr()` | 追加 C 字符串 |
| 函数 | `dsx_string_append()` | 追加另一个 `DsxString` |
| 函数 | `dsx_string_concat()` | 拼接两个字符串到新对象 |
| 函数 | `dsx_string_slice()` | 截取子串到新对象 |
| 函数 | `dsx_string_reverse()` | 原地反转 |
| 函数 | `dsx_string_find_cstr()` | 查找子串 |
| 函数 | `dsx_string_find_char()` | 查找字符 |
| 函数 | `dsx_string_starts_with_cstr()` | 判断前缀 |
| 函数 | `dsx_string_ends_with_cstr()` | 判断后缀 |
| 函数 | `dsx_string_list_init()` | 初始化字符串列表 |
| 函数 | `dsx_string_list_free()` | 释放字符串列表 |
| 函数 | `dsx_string_split_char()` | 按字符分割 |
| 函数 | `dsx_string_split_cstr()` | 按字符串分割 |
| 函数 | `dsx_string_printf()` | 格式化写入 |
| 函数 | `dsx_string_appendf()` | 格式化追加 |
| 函数 | `dsx_string_scanf()` | 从字符串格式化读取 |

## API 参考

### `DsxString`

```c
typedef struct DsxString {
    char* data;
    int size;
    int capacity;
} DsxString;
```

表示一个可变长度字符串。`data` 始终用于保存以 `'\0'` 结尾的字符缓冲区；`size` 是有效字符数，不包含末尾 `'\0'`；`capacity` 是已分配缓冲区容量，包含末尾 `'\0'` 的空间。

用户通常不需要直接修改字段，应通过 API 操作。成功初始化或创建的 `DsxString` 最后应调用 `dsx_string_free()`。

### `DsxStringList`

```c
typedef struct DsxStringList {
    DsxString* items;
    int size;
    int capacity;
} DsxStringList;
```

保存多个 `DsxString` 的动态数组，主要作为 `dsx_string_split_char()` 和 `dsx_string_split_cstr()` 的输出容器。使用前必须调用 `dsx_string_list_init()`，使用后调用 `dsx_string_list_free()`。

### `dsx_string_init()`

```c
DsxStatus dsx_string_init(DsxString* s);
```

初始化为空字符串。

参数：`s` 为待初始化的字符串对象指针。

返回值：成功返回 `DSX_OK`；`s == NULL` 返回 `DSX_INVALID`；内存申请失败返回 `DSX_NOMEM`。

### `dsx_string_from_cstr()`

```c
DsxStatus dsx_string_from_cstr(DsxString* s, const char* cstr);
```

从以 `'\0'` 结尾的 C 字符串创建 `DsxString`。

参数：`s` 为输出对象，`cstr` 为源字符串。

返回值：成功返回 `DSX_OK`；参数为空返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_from_n()`

```c
DsxStatus dsx_string_from_n(DsxString* s, const char* data, int n);
```

复制 `data` 起始的前 `n` 个字符创建字符串，并额外补上末尾 `'\0'`。

参数：`s` 为输出对象，`data` 为源字符区间起点，`n` 为复制字符数。

返回值：成功返回 `DSX_OK`；`s` 或 `data` 为空、`n < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_free()`

```c
void dsx_string_free(DsxString* s);
```

释放字符串内部缓冲区，并把 `data` 置为 `NULL`，`size` 和 `capacity` 置为 `0`。

参数：`s` 为字符串对象指针；传入 `NULL` 时不做任何操作。

返回值：无。

### `dsx_string_c_str()`

```c
const char* dsx_string_c_str(const DsxString* s);
```

取得可用于 `printf("%s", ...)` 的 C 字符串指针。

参数：`s` 为字符串对象指针。

返回值：若 `s` 有效，返回 `s->data`；若 `s` 或 `s->data` 为空，返回空字符串 `""`。

### `dsx_string_size()`

```c
int dsx_string_size(const DsxString* s);
```

返回字符串有效字符数，不包含末尾 `'\0'`。

参数：`s` 为字符串对象指针。

返回值：有效时返回 `s->size`；无效时返回 `0`。

### `dsx_string_empty()`

```c
int dsx_string_empty(const DsxString* s);
```

判断字符串是否为空。

参数：`s` 为字符串对象指针。

返回值：为空或无效时返回 `1`，非空返回 `0`。

### `dsx_string_clear()`

```c
void dsx_string_clear(DsxString* s);
```

清空字符串内容，但不释放已有容量。

参数：`s` 为字符串对象指针；对象无效时不做任何操作。

返回值：无。

### `dsx_string_reserve()`

```c
DsxStatus dsx_string_reserve(DsxString* s, int capacity);
```

确保字符串容量至少为 `capacity`。容量包含末尾 `'\0'` 的空间。

参数：`s` 为字符串对象，`capacity` 为目标容量。

返回值：成功返回 `DSX_OK`；对象无效或 `capacity < 1` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_at()`

```c
DsxStatus dsx_string_at(const DsxString* s, int index, char* out);
```

读取下标 `index` 处的字符。

参数：`s` 为字符串对象，`index` 为从 `0` 开始的下标，`out` 接收字符。

返回值：成功返回 `DSX_OK`；对象无效、`out == NULL` 或下标越界返回 `DSX_INVALID`。

### `dsx_string_set()`

```c
DsxStatus dsx_string_set(DsxString* s, int index, char ch);
```

把下标 `index` 处的字符改为 `ch`。

参数：`s` 为字符串对象，`index` 为从 `0` 开始的下标，`ch` 为新字符。

返回值：成功返回 `DSX_OK`；对象无效或下标越界返回 `DSX_INVALID`。

### `dsx_string_push_back()`

```c
DsxStatus dsx_string_push_back(DsxString* s, char ch);
```

在字符串末尾追加一个字符，并保持末尾 `'\0'`。

参数：`s` 为字符串对象，`ch` 为追加字符。

返回值：成功返回 `DSX_OK`；对象无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_pop_back()`

```c
DsxStatus dsx_string_pop_back(DsxString* s, char* out);
```

删除并可选返回末尾字符。

参数：`s` 为字符串对象；`out` 不为 `NULL` 时接收被删除字符。

返回值：成功返回 `DSX_OK`；对象无效返回 `DSX_INVALID`；空字符串返回 `DSX_EMPTY`。

### `dsx_string_assign_cstr()`

```c
DsxStatus dsx_string_assign_cstr(DsxString* s, const char* cstr);
```

用 C 字符串替换 `s` 的当前内容。`s` 必须已经初始化。

参数：`s` 为目标字符串，`cstr` 为源字符串。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_append_cstr()`

```c
DsxStatus dsx_string_append_cstr(DsxString* s, const char* suffix);
```

把 C 字符串追加到 `s` 末尾。

参数：`s` 为目标字符串，`suffix` 为要追加的 C 字符串。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_append()`

```c
DsxStatus dsx_string_append(DsxString* s, const DsxString* suffix);
```

把另一个 `DsxString` 的内容追加到 `s` 末尾。

参数：`s` 为目标字符串，`suffix` 为要追加的字符串。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_concat()`

```c
DsxStatus dsx_string_concat(
    const DsxString* a,
    const DsxString* b,
    DsxString* out
);
```

把 `a` 和 `b` 拼接成一个新的 `DsxString`，写入 `out`。`out` 不应指向已初始化且未释放的字符串，否则会覆盖对象状态并造成资源泄漏。

参数：`a`、`b` 为输入字符串，`out` 为输出字符串。

返回值：成功返回 `DSX_OK`；参数无效返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_slice()`

```c
DsxStatus dsx_string_slice(
    const DsxString* s,
    int start,
    int len,
    DsxString* out
);
```

截取区间 `[start, start + len)` 到新的 `DsxString`。

参数：`s` 为源字符串，`start` 为起始下标，`len` 为截取长度，`out` 为输出字符串。

返回值：成功返回 `DSX_OK`；参数无效或区间越界返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_reverse()`

```c
DsxStatus dsx_string_reverse(DsxString* s);
```

原地反转字符串中的字符。

参数：`s` 为待反转字符串。

返回值：成功返回 `DSX_OK`；对象无效返回 `DSX_INVALID`。

### `dsx_string_find_cstr()`

```c
int dsx_string_find_cstr(const DsxString* s, const char* needle);
```

查找子串 `needle` 第一次出现的位置。

参数：`s` 为源字符串，`needle` 为要查找的 C 字符串。

返回值：找到时返回起始下标；未找到或参数无效返回 `-1`；空子串返回 `0`。

### `dsx_string_find_char()`

```c
int dsx_string_find_char(const DsxString* s, char ch);
```

查找字符 `ch` 第一次出现的位置。

参数：`s` 为源字符串，`ch` 为目标字符。

返回值：找到时返回下标；未找到或参数无效返回 `-1`。

### `dsx_string_starts_with_cstr()`

```c
int dsx_string_starts_with_cstr(const DsxString* s, const char* prefix);
```

判断字符串是否以 `prefix` 开头。

参数：`s` 为源字符串，`prefix` 为前缀。

返回值：匹配返回 `1`；不匹配或参数无效返回 `0`。

### `dsx_string_ends_with_cstr()`

```c
int dsx_string_ends_with_cstr(const DsxString* s, const char* suffix);
```

判断字符串是否以 `suffix` 结尾。

参数：`s` 为源字符串，`suffix` 为后缀。

返回值：匹配返回 `1`；不匹配或参数无效返回 `0`。

### `dsx_string_list_init()`

```c
DsxStatus dsx_string_list_init(DsxStringList* list);
```

初始化字符串列表。

参数：`list` 为待初始化列表。

返回值：成功返回 `DSX_OK`；`list == NULL` 返回 `DSX_INVALID`。

### `dsx_string_list_free()`

```c
void dsx_string_list_free(DsxStringList* list);
```

释放列表中每个字符串以及列表数组本身，并把字段清零。

参数：`list` 为字符串列表；传入 `NULL` 时不做任何操作。

返回值：无。

### `dsx_string_split_char()`

```c
DsxStatus dsx_string_split_char(
    const DsxString* s,
    char delim,
    DsxStringList* out
);
```

按单个字符分割字符串。连续分隔符会产生空字符串片段。

参数：`s` 为源字符串，`delim` 为分隔字符，`out` 为已初始化且未包含项目的输出列表。

返回值：成功返回 `DSX_OK`；参数无效或 `out->items != NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_split_cstr()`

```c
DsxStatus dsx_string_split_cstr(
    const DsxString* s,
    const char* delim,
    DsxStringList* out
);
```

按字符串分隔符分割。分隔符不能为空字符串。

参数：`s` 为源字符串，`delim` 为分隔符，`out` 为已初始化且未包含项目的输出列表。

返回值：成功返回 `DSX_OK`；参数无效、空分隔符或 `out->items != NULL` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_printf()`

```c
DsxStatus dsx_string_printf(DsxString* s, const char* fmt, ...);
```

按照 `printf` 风格格式化写入字符串，覆盖原内容。`s` 必须已经初始化。

参数：`s` 为目标字符串，`fmt` 为格式串，后续参数按格式串提供。

返回值：成功返回 `DSX_OK`；参数无效或格式化失败返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_appendf()`

```c
DsxStatus dsx_string_appendf(DsxString* s, const char* fmt, ...);
```

按照 `printf` 风格格式化并追加到字符串末尾。

参数：`s` 为目标字符串，`fmt` 为格式串，后续参数按格式串提供。

返回值：成功返回 `DSX_OK`；参数无效或格式化失败返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `dsx_string_scanf()`

```c
int dsx_string_scanf(const DsxString* s, const char* fmt, ...);
```

按照 `scanf` 风格从字符串内容中读取数据。

参数：`s` 为源字符串，`fmt` 为格式串，后续参数为输出地址。

返回值：参数无效返回 `-1`；否则返回 `vsscanf` 的结果，即成功匹配并赋值的项目数。

## 示例

### 创建、追加和释放

```c
#include <stdio.h>
#include "dsx/strutils.h"

int main(void) {
    DsxString s;

    if (dsx_string_from_cstr(&s, "hello") != DSX_OK) {
        return 1;
    }

    dsx_string_append_cstr(&s, " world");
    printf("%s\n", dsx_string_c_str(&s));

    dsx_string_free(&s);
    return 0;
}
```

### 截取与查找

```c
#include "dsx/strutils.h"

int main(void) {
    DsxString s, word;
    int pos;

    dsx_string_from_cstr(&s, "path/to/file.txt");
    pos = dsx_string_find_cstr(&s, "file");

    if (pos >= 0) {
        dsx_string_slice(&s, pos, 8, &word);
        dsx_string_free(&word);
    }

    dsx_string_free(&s);
    return 0;
}
```

### 分割字符串

```c
#include <stdio.h>
#include "dsx/strutils.h"

int main(void) {
    DsxString s;
    DsxStringList parts;
    int i;

    dsx_string_from_cstr(&s, "a,,b");
    dsx_string_list_init(&parts);

    if (dsx_string_split_char(&s, ',', &parts) == DSX_OK) {
        for (i = 0; i < parts.size; i++) {
            printf("[%s]\n", dsx_string_c_str(&parts.items[i]));
        }
    }

    dsx_string_list_free(&parts);
    dsx_string_free(&s);
    return 0;
}
```

### 格式化构造字符串

```c
#include <stdio.h>
#include "dsx/strutils.h"

int main(void) {
    DsxString s;
    int id;
    char name[32];

    dsx_string_init(&s);
    dsx_string_printf(&s, "%d:%s", 7, "alice");
    dsx_string_appendf(&s, ":%d", 95);

    if (dsx_string_scanf(&s, "%d:%31[^:]", &id, name) == 2) {
        printf("%d %s\n", id, name);
    }

    dsx_string_free(&s);
    return 0;
}
```
