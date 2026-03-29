#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 比较函数，用于qsort排序
int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

char **strings;
int n;
int main() {
    scanf("%d", &n);
    strings = (char **)malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        strings[i] = (char *)malloc(1005 * sizeof(char)); // 最大长度1000 + 1个结束符
        scanf("%s",strings[i]);
    }
    qsort(strings, n, sizeof(char *), compare);
    for (int i = 0; i < n; i++) {
        puts(strings[i]);
    }
    return 0;
}