#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        ll k;
        cin >> n >> m >> k;
        
        vector<int> a(m);
        for (int i = 0; i < m; ++i) cin >> a[i];
        
        vector<int> x(n), y(n), z(n);
        vector<ll> extra(n);
        ll sum_y = 0;
        for (int i = 0; i < n; ++i) {
            cin >> x[i] >> y[i] >> z[i];
            extra[i] = (ll)z[i] - y[i];
            sum_y += y[i];
        }
        
        if (sum_y > k) {
            cout << "0\n";
            continue;
        }
        ll remain = k - sum_y;  // 可用于升级的预算
        
        // 预处理：suffix[b] = beauty >= b 的盒子数量
        vector<int> suffix(m + 2, 0);
        sort(a.begin(), a.end());
        int ptr = m - 1;
        for (int b = m; b >= 1; --b) {
            while (ptr >= 0 && a[ptr] >= b) --ptr;
            suffix[b] = m - 1 - ptr;
        }
        
        // 计算最多能用盒子“免费”happy 的朋友数（贪心：优先满足 xi 小的）
        vector<pair<int, int>> friends(n);
        for (int i = 0; i < n; ++i) friends[i] = {x[i], i};
        sort(friends.begin(), friends.end());  // 按 xi 升序
        
        int free_happy = 0;
        int used_boxes = 0;
        for (int i = 0; i < n; ++i) {
            int req = friends[i].first;
            if (suffix[req] > used_boxes) {
                ++free_happy;
                ++used_boxes;
            }
        }
        
        // 所有额外花费（升级到 zi）排序
        vector<ll> extras = extra;
        sort(extras.begin(), extras.end());
        
        // 二分答案：最多能 happy 多少人
        int low = 0, high = n;
        while (low < high) {
            int mid = (low + high + 1) / 2;
            
            if (mid <= free_happy) {
                // 全靠盒子就够了，额外花费 0
                low = mid;
                continue;
            }
            
            // 需要额外付费 happy 的数量
            int need_pay = mid - free_happy;
            if (need_pay > n) {  // 不可能
                high = mid - 1;
                continue;
            }
            
            ll cost = 0;
            for (int i = 0; i < need_pay; ++i) {
                cost += extras[i];
                if (cost > remain) break;
            }
            
            if (cost <= remain) {
                low = mid;
            } else {
                high = mid - 1;
            }
        }
        cout << low << "\n";
    }
    return 0;
}