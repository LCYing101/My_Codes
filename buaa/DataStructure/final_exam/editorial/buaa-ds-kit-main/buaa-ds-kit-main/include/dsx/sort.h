#ifndef DSX_SORT_H
#define DSX_SORT_H

#include "common.h"

#define DSX_DECLARE_SORT(Prefix, Type, less)                                   \
    static inline void _##Prefix##_swap(Type* a, Type* b) {                    \
        Type tmp = *a;                                                         \
        *a = *b;                                                               \
        *b = tmp;                                                              \
    }                                                                          \
                                                                               \
    static inline void Prefix##_insertion_sort(Type a[], int n) {              \
        int i, j;                                                              \
        Type tmp;                                                              \
        for (i = 1; i < n; i++) {                                              \
            tmp = a[i];                                                        \
            for (j = i - 1; j >= 0 && less(tmp, a[j]); j--) a[j + 1] = a[j];   \
            a[j + 1] = tmp;                                                    \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void Prefix##_binary_insertion_sort(Type a[], int n) {       \
        int i, j, low, high, mid;                                              \
        Type tmp;                                                              \
        for (i = 1; i < n; i++) {                                              \
            tmp = a[i];                                                        \
            low = 0;                                                           \
            high = i - 1;                                                      \
            while (low <= high) {                                              \
                mid = (low + high) / 2;                                        \
                if (less(tmp, a[mid])) high = mid - 1;                         \
                else low = mid + 1;                                            \
            }                                                                  \
            for (j = i - 1; j >= low; j--) a[j + 1] = a[j];                    \
            a[low] = tmp;                                                      \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void Prefix##_selection_sort(Type a[], int n) {              \
        int i, j, d;                                                           \
        for (i = 0; i < n - 1; i++) {                                          \
            d = i;                                                             \
            for (j = i + 1; j < n; j++)                                        \
                if (less(a[j], a[d])) d = j;                                   \
            if (d != i) _##Prefix##_swap(&a[d], &a[i]);                        \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void Prefix##_bubble_sort(Type a[], int n) {                 \
        int i, j, flag = 1;                                                    \
        for (i = n - 1; i > 0 && flag == 1; i--) {                             \
            flag = 0;                                                          \
            for (j = 0; j < i; j++) {                                          \
                if (less(a[j + 1], a[j])) {                                    \
                    _##Prefix##_swap(&a[j], &a[j + 1]);                        \
                    flag = 1;                                                  \
                }                                                              \
            }                                                                  \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void Prefix##_shell_sort(Type a[], int n) {                  \
        int i, j, flag, gap = n;                                               \
        while (gap > 1) {                                                      \
            gap = gap / 2;                                                     \
            do {                                                               \
                flag = 0;                                                      \
                for (i = 0; i < n - gap; i++) {                                \
                    j = i + gap;                                               \
                    if (less(a[j], a[i])) {                                    \
                        _##Prefix##_swap(&a[i], &a[j]);                        \
                        flag = 1;                                              \
                    }                                                          \
                }                                                              \
            } while (flag != 0);                                               \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_heap_adjust(Type a[], int i, int n) {       \
        int j;                                                                 \
        Type tmp;                                                              \
        tmp = a[i];                                                            \
        j = 2 * i + 1;                                                         \
        while (j < n) {                                                        \
            if (j + 1 < n && less(a[j], a[j + 1])) j++;                        \
            if (less(tmp, a[j])) {                                             \
                a[(j - 1) / 2] = a[j];                                         \
                j = 2 * j + 1;                                                 \
            } else break;                                                      \
        }                                                                      \
        a[(j - 1) / 2] = tmp;                                                  \
    }                                                                          \
                                                                               \
    static inline void Prefix##_heap_sort(Type a[], int n) {                   \
        int i;                                                                 \
        for (i = n / 2 - 1; i >= 0; i--) _##Prefix##_heap_adjust(a, i, n);     \
        for (i = n - 1; i >= 1; i--) {                                         \
            _##Prefix##_swap(&a[i], &a[0]);                                    \
            _##Prefix##_heap_adjust(a, 0, i);                                  \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_merge(                                      \
        Type a[], Type tmp[], int left, int leftend, int rightend              \
    ) {                                                                        \
        int i = left, j = leftend + 1, q = left;                               \
        while (i <= leftend && j <= rightend) {                                \
            if (!less(a[j], a[i])) tmp[q++] = a[i++];                          \
            else tmp[q++] = a[j++];                                            \
        }                                                                      \
        while (i <= leftend) tmp[q++] = a[i++];                                \
        while (j <= rightend) tmp[q++] = a[j++];                               \
        for (i = left; i <= rightend; i++) a[i] = tmp[i];                      \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_merge_sort_range(                           \
        Type a[], Type tmp[], int left, int right                              \
    ) {                                                                        \
        int center;                                                            \
        if (left < right) {                                                    \
            center = (left + right) / 2;                                       \
            _##Prefix##_merge_sort_range(a, tmp, left, center);                \
            _##Prefix##_merge_sort_range(a, tmp, center + 1, right);           \
            _##Prefix##_merge(a, tmp, left, center, right);                    \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_merge_sort(Type a[], Type tmp[], int n) { \
        if (n < 0 || (n > 0 && (a == 0 || tmp == 0))) return DSX_INVALID;      \
        if (n > 1) _##Prefix##_merge_sort_range(a, tmp, 0, n - 1);             \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_quick_range(                                \
        Type a[], int left, int right                                          \
    ) {                                                                        \
        int i, j;                                                              \
        Type pivot;                                                            \
        if (left < right) {                                                    \
            i = left;                                                          \
            j = right + 1;                                                     \
            pivot = a[left];                                                   \
            while (1) {                                                        \
                do {                                                           \
                    i++;                                                       \
                } while (i != right && less(a[i], pivot));                     \
                do {                                                           \
                    j--;                                                       \
                } while (j != left && less(pivot, a[j]));                      \
                if (i < j) _##Prefix##_swap(&a[i], &a[j]);                     \
                else break;                                                    \
            }                                                                  \
            _##Prefix##_swap(&a[left], &a[j]);                                 \
            _##Prefix##_quick_range(a, left, j - 1);                           \
            _##Prefix##_quick_range(a, j + 1, right);                          \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline void Prefix##_quick_sort(Type a[], int n) {                  \
        if (n > 1) _##Prefix##_quick_range(a, 0, n - 1);                       \
    }

#endif
