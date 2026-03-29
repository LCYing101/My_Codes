#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 比较函数，用于排序
int compare(const void *a, const void *b) {
    long long diff = *(long long*)b - *(long long*)a;
    if (diff > 0) return 1;
    if (diff < 0) return -1;
    return 0;
}

// 验证给定时间x是否可行
bool canRun(long long x, int n, int m, long long batteries[]) {
    long long total = 0;
    int count = 0;
    
    // 从大到小遍历电池
    for (int i = 0; i < m; i++) {
        if (batteries[i] >= x) {
            count++;  // 这个电池可以单独支撑一台电脑
        } else {
            total += batteries[i];  // 累积小电池的电量
        }
        
        // 如果已经有足够多的电池或者累积电量足够
        if (count >= n) return true;
        if (total >= x * (n - count)) return true;
    }
    
    return false;
}

int main() {
    int n, m;
    scanf("%d", &n);
    scanf("%d", &m);
    
    long long *batteries = (long long*)malloc(m * sizeof(long long));
    for (int i = 0; i < m; i++) {
        scanf("%lld", &batteries[i]);
    }
    
    // 将电池按电量从大到小排序
    qsort(batteries, m, sizeof(long long), compare);
    
    // 计算二分的上下界
    long long left = 0, right = 0;
    for (int i = 0; i < m; i++) {
        right += batteries[i];
    }
    right /= n;  // 平均每台电脑的最大可能时间
    
    // 二分搜索最大运行时间
    long long answer = 0;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        
        if (canRun(mid, n, m, batteries)) {
            answer = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    printf("%lld\n", answer);
    free(batteries);
    return 0;
}