#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> m(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> m[i];
    }

    ll total_mass = 0;
    ll total_moment = 0;
    for (int i = 1; i <= n; ++i) {
        total_mass += m[i];
        total_moment += (ll)m[i] * i;
    }

    // 我们要枚举所有大小为 k 的子集
    // 使用 bitmask 方式，状态数 2^20 ≈ 1e6，可接受
    bool possible = false;

    int max_mask = 1 << n;  // 0 ~ (1<<n)-1
    for (int mask = 0; mask < max_mask; ++mask) {
        if (__builtin_popcount(mask) != k) continue;

        ll rem_mass = 0;
        ll rem_moment = 0;

        for (int i = 0; i < n; ++i) {  // i 从 0 到 n-1，对应位置 1 到 n
            if (mask & (1 << i)) {
                int pos = i + 1;
                rem_mass += m[pos];
                rem_moment += (ll)m[pos] * pos;
            }
        }

        // 核心判断：移除部分是否满足 rem_moment * total_mass == total_moment * rem_mass
        // 两边都是 long long，避免溢出
        if (rem_moment * total_mass == total_moment * rem_mass) {
            possible = true;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << '\n';

    return 0;
}