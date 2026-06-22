# `dsx/common.h`

## 总览

`dsx/common.h` 定义 DSX 各头文件共用的状态码和小型工具宏。其他 DSX 头文件会包含它；如果只需要统一错误码、静态数组长度、交换变量或可选断言，也可以单独包含。

```c
#include "dsx/common.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 枚举 | `DsxStatus` | DSX API 统一使用的操作结果 |
| 枚举 | `DsxElementOp` | 容器元素生命周期操作类型 |
| 宏 | `DSX_ASSERT(expr)` | 可选断言；默认无操作 |
| 宏 | `DSX_ARRAY_LEN(a)` | 计算静态数组元素个数 |
| 宏 | `DSX_SWAP(Type, a, b)` | 交换两个同类型左值 |

## API 参考

### `DSX_ASSERT(expr)`

可选断言宏。默认情况下，`DSX_ASSERT(expr)` 会展开为 `((void)0)`，不会检查表达式，也不会引入运行时开销。

如果在包含 `dsx/common.h` 之前定义 `DSX_ENABLE_ASSERT`，该宏会包含 `<assert.h>` 并展开为标准库的 `assert(expr)`。此时 `expr` 为假时会触发断言失败。

参数：

| 参数 | 说明 |
| --- | --- |
| `expr` | 要检查的 C 表达式 |

返回值：无。

### `DSX_ARRAY_LEN(a)`

返回静态数组 `a` 的元素个数，结果类型为 `int`。

参数：

| 参数 | 说明 |
| --- | --- |
| `a` | 编译期可见长度的真实数组 |

返回值：`sizeof(a) / sizeof(a[0])` 的结果转换为 `int`。

注意：不要把指针传给 `DSX_ARRAY_LEN`。数组作为函数参数传入后会退化为指针，此时该宏不能得到原数组长度。

### `DSX_SWAP(Type, a, b)`

交换两个同类型变量或数组元素。宏内部会声明一个 `Type` 类型的临时变量，并对 `a`、`b` 做赋值交换。

参数：

| 参数 | 说明 |
| --- | --- |
| `Type` | 被交换值的类型 |
| `a` | 第一个可赋值表达式 |
| `b` | 第二个可赋值表达式 |

返回值：无。

### `DsxElementOp`

支持自定义元素生命周期的容器会调用用户提供的操作函数：

```c
void ops(DsxElementOp op, const Type* src, Type* dest);
```

`op` 的含义如下：

| 枚举值 | `src` | `dest` | 说明 |
| --- | --- | --- | --- |
| `DSX_OP_DEFAULT_CONSTRUCT` | `NULL` | 未初始化存储 | 默认构造元素 |
| `DSX_OP_COPY_CONSTRUCT` | 已初始化源元素 | 未初始化存储 | 复制构造新元素 |
| `DSX_OP_MOVE_CONSTRUCT` | 已初始化源元素 | 未初始化存储 | 移动构造新元素，源元素之后仍必须可析构 |
| `DSX_OP_DESTROY` | 待析构元素 | `NULL` | 释放元素内部资源 |
| `DSX_OP_COPY_ASSIGN` | 已初始化源元素 | 已初始化目标元素 | 复制赋值 |
| `DSX_OP_MOVE_ASSIGN` | 已初始化源元素 | 已初始化目标元素 | 移动赋值，源元素之后仍必须可析构 |

兼容说明：早期 `dsx/vector.h` 使用 `DsxVectorOp` 和 `OPS_*` 名称。现在
`DsxVectorOp` 是 `DsxElementOp` 的别名，`OPS_*` 也仍可继续使用。

### `DsxStatus`

DSX 函数常用的状态码枚举。

| 枚举值 | 说明 |
| --- | --- |
| `DSX_OK` | 操作成功 |
| `DSX_FULL` | 固定容量结构已满，例如堆无法继续插入 |
| `DSX_EMPTY` | 结构为空，例如空字符串无法弹出字符 |
| `DSX_NOMEM` | 动态内存申请失败 |
| `DSX_NOT_FOUND` | 要查找或删除的目标不存在 |
| `DSX_INVALID` | 参数为空、容量非法、下标越界或输入格式不合法 |

返回值：该枚举本身通常作为函数返回值使用。调用者应至少判断是否等于 `DSX_OK`。

## 示例

### 统一处理返回码

```c
#include "dsx/common.h"
#include "dsx/strutils.h"

int main(void) {
    DsxString s;
    DsxStatus status = dsx_string_from_cstr(&s, "hello");

    if (status != DSX_OK) {
        return 1;
    }

    dsx_string_free(&s);
    return 0;
}
```

### 计算数组长度并交换元素

```c
#include "dsx/common.h"

int main(void) {
    int values[] = {3, 1, 2};
    int n = DSX_ARRAY_LEN(values);

    DSX_SWAP(int, values[0], values[n - 1]);
    return values[0] == 2 ? 0 : 1;
}
```

### 启用断言检查

```c
#define DSX_ENABLE_ASSERT
#include "dsx/common.h"

int main(void) {
    int n = 4;
    DSX_ASSERT(n > 0);
    return 0;
}
```
