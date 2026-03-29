#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 1.57079632679489661923
#define MAX_N 100000

typedef struct {
    double left;
    double right;
} Interval;

Interval intervals[MAX_N];
int interval_count = 0;

// 比较函数用于区间排序
int compare_intervals(const void* a, const void* b) {
    Interval* ia = (Interval*)a;
    Interval* ib = (Interval*)b;
    if (ia->left < ib->left) return -1;
    if (ia->left > ib->left) return 1;
    return 0;
}

// 合并重叠区间
double merge_intervals() {
    if (interval_count == 0) return 0.0;
    
    qsort(intervals, interval_count, sizeof(Interval), compare_intervals);
    
    double total_danger = 0.0;
    double current_left = intervals[0].left;
    double current_right = intervals[0].right;
    
    for (int i = 1; i < interval_count; i++) {
        if (intervals[i].left <= current_right) {
            // 区间重叠，合并
            if (intervals[i].right > current_right) {
                current_right = intervals[i].right;
            }
        } else {
            // 不重叠，计算当前区间长度并开始新区间
            total_danger += (current_right - current_left);
            current_left = intervals[i].left;
            current_right = intervals[i].right;
        }
    }
    
    // 添加最后一个区间
    total_danger += (current_right - current_left);
    
    return total_danger;
}

int main() {
    int n;
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) {
        int x, y, r;
        scanf("%d %d %d", &x, &y, &r);
        double distance = sqrt((double)x * x + (double)y * y);
        double center_angle = atan2(y, x);
        double angle_range = asin((double)r / distance);
        double left_angle = center_angle - angle_range;
        double right_angle = center_angle + angle_range;
        if (left_angle < 0) left_angle = 0;
        if (right_angle > PI) right_angle = PI;
        if (left_angle < right_angle) {
            intervals[interval_count].left = left_angle;
            intervals[interval_count].right = right_angle;
            interval_count++;
        }
    }
    
    // 合并区间并计算总危险角度范围
    double total_danger_angle = merge_intervals();
    double safe_probability = (PI - total_danger_angle) / PI;
    
    printf("%.3lf\n", safe_probability);
    
    return 0;
}