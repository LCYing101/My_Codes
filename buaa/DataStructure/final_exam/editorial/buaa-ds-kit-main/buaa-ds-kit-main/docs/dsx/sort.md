# `dsx/sort.h`

## 总览

`dsx/sort.h` 用 `DSX_DECLARE_SORT` 为指定元素类型生成一组静态内联排序函数。它适合在头文件中为 `int`、结构体或自定义记录类型快速实例化常见排序算法。

```c
#include "dsx/sort.h"
```

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_SORT(Prefix, Type, less)` | 生成指定类型的排序函数 |
| 生成函数 | `Prefix_insertion_sort()` | 直接插入排序 |
| 生成函数 | `Prefix_binary_insertion_sort()` | 折半插入排序 |
| 生成函数 | `Prefix_selection_sort()` | 选择排序 |
| 生成函数 | `Prefix_bubble_sort()` | 冒泡排序 |
| 生成函数 | `Prefix_shell_sort()` | Shell 排序 |
| 生成函数 | `Prefix_heap_sort()` | 堆排序 |
| 生成函数 | `Prefix_merge_sort()` | 归并排序，需要辅助数组 |
| 生成函数 | `Prefix_quick_sort()` | 快速排序 |

`less(a, b)` 是用户提供的比较函数或宏，返回非零表示 `a` 应排在 `b` 前面。若 `less(a, b)` 为 `a < b`，生成的是升序排序；若为 `a > b`，生成的是降序排序。

## API 参考

### `DSX_DECLARE_SORT(Prefix, Type, less)`

声明并定义一组以 `Prefix` 为前缀、处理 `Type` 数组的排序函数。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成函数名前缀，例如 `IntSort` |
| `Type` | 数组元素类型，例如 `int` 或结构体类型 |
| `less` | 比较操作，形如 `less(a, b)`，返回 `a` 是否排在 `b` 前面 |

返回值：宏本身无返回值；展开后会生成下列 API。

### `Prefix_insertion_sort()`

```c
void Prefix_insertion_sort(Type a[], int n);
```

对数组做直接插入排序。

参数：

| 参数 | 说明 |
| --- | --- |
| `a` | 待排序数组 |
| `n` | 元素个数 |

返回值：无。

### `Prefix_binary_insertion_sort()`

```c
void Prefix_binary_insertion_sort(Type a[], int n);
```

使用折半查找确定插入位置，再移动元素完成插入排序。它减少比较次数，但仍需要移动元素。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

### `Prefix_selection_sort()`

```c
void Prefix_selection_sort(Type a[], int n);
```

每轮选择剩余元素中最靠前的元素并放到当前位置。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

### `Prefix_bubble_sort()`

```c
void Prefix_bubble_sort(Type a[], int n);
```

使用冒泡方式交换相邻逆序元素。实现包含提前结束标记，若一轮没有交换会停止。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

### `Prefix_shell_sort()`

```c
void Prefix_shell_sort(Type a[], int n);
```

使用递减间隔的 Shell 排序。当前实现每次将间隔减半。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

### `Prefix_heap_sort()`

```c
void Prefix_heap_sort(Type a[], int n);
```

使用堆排序对数组原地排序。根据 `less` 的定义构造内部堆，并最终得到与 `less` 一致的顺序。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

### `Prefix_merge_sort()`

```c
DsxStatus Prefix_merge_sort(Type a[], Type tmp[], int n);
```

使用归并排序。调用者必须提供长度至少为 `n` 的辅助数组 `tmp`。

参数：

| 参数 | 说明 |
| --- | --- |
| `a` | 待排序数组 |
| `tmp` | 辅助数组，长度至少为 `n` |
| `n` | 元素个数 |

返回值：

| 返回值 | 说明 |
| --- | --- |
| `DSX_OK` | 排序成功，`n <= 1` 也视为成功 |
| `DSX_INVALID` | `n < 0`，或 `n > 0` 时 `a` / `tmp` 为空 |

### `Prefix_quick_sort()`

```c
void Prefix_quick_sort(Type a[], int n);
```

使用快速排序。当前实现选择区间第一个元素作为枢轴。

参数：`a` 为待排序数组，`n` 为元素个数。

返回值：无。

## 示例

### 对整数升序排序

```c
#include "dsx/sort.h"

static inline int int_less(int a, int b) {
    return a < b;
}

DSX_DECLARE_SORT(IntSort, int, int_less)

int main(void) {
    int a[] = {5, 1, 4, 2};
    IntSort_quick_sort(a, 4);
    return 0;
}
```

### 使用归并排序

```c
#include "dsx/sort.h"

static inline int int_less(int a, int b) {
    return a < b;
}

DSX_DECLARE_SORT(IntSort, int, int_less)

int main(void) {
    int a[] = {3, 2, 1};
    int tmp[3];

    if (IntSort_merge_sort(a, tmp, 3) != DSX_OK) {
        return 1;
    }
    return 0;
}
```

### 按结构体字段排序

```c
#include "dsx/sort.h"

typedef struct Student {
    int id;
    int score;
} Student;

static inline int student_score_less(Student a, Student b) {
    return a.score < b.score;
}

DSX_DECLARE_SORT(StudentSort, Student, student_score_less)

int main(void) {
    Student s[] = {{1, 90}, {2, 75}, {3, 88}};
    StudentSort_heap_sort(s, 3);
    return 0;
}
```
