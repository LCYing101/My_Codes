#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;

    for (int test = 0; test < t; ++test) {
        int n;
        cin >> n;

        vector<ll> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        vector<int> b(n);
        for (int i = 0; i < n; ++i) {
            cin >> b[i];
        }

        // 剑的强度 降序排序
        sort(a.rbegin(), a.rend());

        // 前缀和：完成前 k 个关卡需要的总攻击次数
        vector<ll> pref(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            pref[i] = pref[i - 1] + b[i - 1];
        }

        ll ans = 0;

        // 枚举能通关的关卡数 k
        for (int k = 1; k <= n; ++k) {
            ll need = pref[k];
            // 如果需要的剑数量超过总数，直接后面都不可能了
            if (need > n) {
                break;
            }
            // 第 need 把最强的剑（0-based 下标 need-1）决定了当前能选的最大 x
            ll x = a[need - 1];
            ans = max(ans, x * k);
        }

        // k=0 的情况得分是 0，不需要特别处理

        cout << ans << '\n';
    }

    return 0;
}