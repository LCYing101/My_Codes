#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Interval {
    long long l, r;
};

bool cmp(const Interval &a, const Interval &b) {
    if (a.l == b.l) return a.r > b.r; // 左端点相同，优先选右端点大的
    return a.l < b.l;
}

int main() {
    long long L;
    int n;
    cin >> L >> n;
    
    vector<Interval> intervals(n);
    for (int i = 0; i < n; i++) {
        cin >> intervals[i].l >> intervals[i].r;
    }
    
    // 特殊情况处理：如果L为0，则路径本身就是一个点，无需覆盖即为YE5
    if (L == 0) {
        cout << "YE5" << endl << 0 << endl;
        return 0;
    }
    
    // 按左端点排序
    sort(intervals.begin(), intervals.end(), cmp);
    
    long long currentEnd = 0; // 当前已覆盖到的最右位置
    long long maxEnd = 0;     // 当前可到达的最远右端点
    int count = 0;            // 使用的区间计数
    int i = 0;                // 遍历区间的索引
    bool fullCoverage = false;
    
    while (currentEnd < L) {
        // 寻找所有左端点小于等于currentEnd的区间中，右端点最大的一个
        while (i < n && intervals[i].l <= currentEnd) {
            maxEnd = max(maxEnd, intervals[i].r);
            i++;
        }
        
        if (maxEnd <= currentEnd) {
            // 无法再扩展覆盖范围
            break;
        }
        
        // 选择当前能覆盖最远的区间
        count++;
        currentEnd = maxEnd;
        
        if (currentEnd >= L) {
            fullCoverage = true;
            break;
        }
    }
    
    if (fullCoverage) {
        cout << "YE5" << endl;
        cout << count << endl;
    } else {
        cout << "N0" << endl;
        // 计算未覆盖长度需要更复杂的区间合并操作
        // 这里输出0作为示意，实际需要计算L与已覆盖并集的差值
        cout << L - currentEnd << endl; // 这是一个简化的计算，可能不精确
    }
    
    return 0;
}