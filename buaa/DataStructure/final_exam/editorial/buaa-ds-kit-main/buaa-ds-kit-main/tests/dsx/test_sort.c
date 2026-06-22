#include <stdio.h>

#include "../../include/dsx/sort.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_less(int a, int b) { return a < b; }

DSX_DECLARE_SORT(IntSort, int, int_less)

static int sorted(const int a[], int n) {
    int i;
    for (i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

int main(void) {
    int tmp[8];
    int a1[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a2[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a3[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a4[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a5[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a6[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a7[] = {5, 1, 3, 3, 2, 8, 0, -4};
    int a8[] = {5, 1, 3, 3, 2, 8, 0, -4};
    IntSort_insertion_sort(a1, 8);
    IntSort_binary_insertion_sort(a2, 8);
    IntSort_selection_sort(a3, 8);
    IntSort_bubble_sort(a4, 8);
    IntSort_shell_sort(a5, 8);
    IntSort_heap_sort(a6, 8);
    CHECK(IntSort_merge_sort(a7, tmp, 8) == DSX_OK);
    IntSort_quick_sort(a8, 8);
    CHECK(sorted(a1, 8));
    CHECK(sorted(a2, 8));
    CHECK(sorted(a3, 8));
    CHECK(sorted(a4, 8));
    CHECK(sorted(a5, 8));
    CHECK(sorted(a6, 8));
    CHECK(sorted(a7, 8));
    CHECK(sorted(a8, 8));
    return failures == 0 ? 0 : 1;
}
