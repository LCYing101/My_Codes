#include <bits/stdc++.h>
using namespace std;

// 判断把 y 加到 x 的前面是否不劣于加到后面
// 即 y + x <= x + y （字典序）
bool should_prepend(const string& x, const string& y) {
    // 比较 y + x 和 x + y
    size_t lx = x.size(), ly = y.size();
    size_t i = 0;
    while (i < lx && i < ly) {
        if (y[i] != x[i]) {
            return y[i] < x[i];
        }
        ++i;
    }
    // 走到这里说明较短的那部分是公共前缀
    // 如果 y 是 x 的前缀（ly <= lx），则 y + x = x + y（因为 x 以 y 开头）
    // 如果 x 是 y 的前缀（lx <= ly），则 y + x 以 y 开头，x + y 以 x 开头
    // 但由于前面公共前缀相同，继续比较后面的部分
    // 实际上直接返回 y + x <= x + y 的结果即可安全
    // 在 C++ 中 string 的 + 操作符和 < 操作符已经正确实现了字典序
    return (y + x) <= (x + y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    if (!(cin >> t)) return 0;
    
    while (t--) {
        int n;
        cin >> n;
        vector<string> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
        
        deque<string> deq;
        for (int i = 0; i < n; ++i) {
            const string& s = a[i];
            if (deq.empty()) {
                deq.push_back(s);
                continue;
            }
            
            // 计算当前整体字符串（拼接后）
            // 但我们不需要真的拼接，只需要比较两种方案
            // 先把当前 deq 拼接成一个字符串 current 用于比较
            string current;
            for (const auto& str : deq) {
                current += str;
            }
            
            if (should_prepend(current, s)) {
                deq.push_front(s);
            } else {
                deq.push_back(s);
            }
        }
        
        // 输出最终结果
        for (const auto& str : deq) {
            cout << str;
        }
        cout << '\n';
    }
    return 0;
}