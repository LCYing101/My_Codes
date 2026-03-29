#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;

/**
 * 检查长度 n 是否可行
 */
bool check(ll n, ll s, ll m) {
    ll current_requirement = 0; // 当前位的需求个数

    for (int i = 61; i >= 0; --i) {
        // 如果 s 在这一位有值，增加一个需求量
        if ((s >> i) & 1LL) {
            current_requirement++;
        }

        if (!((m >> i) & 1LL)) {
            // 如果 m 在这一位是 0，当前硬币不可用，全部拆解到下一位
            if (i == 0) return current_requirement == 0;
            // 每一个 2^i 拆成两个 2^{i-1}
            // 检查溢出，如果需求量过大直接返回不可行
            if (current_requirement > 2e18) current_requirement = 2e18; 
            current_requirement *= 2;
        } else {
            // 如果 m 在这一位是 1，最多可以使用 n 个硬币
            ll spill = max(0LL, current_requirement - n);
            if (i == 0) return current_requirement <= n;
            current_requirement = spill * 2;
        }
    }
    return true;
}

void solve() {
    ll s, m;
    if (!(cin >> s >> m)) return;

    ll low = 1, high = s, ans = -1;
    
    // 二分查找最小的数组长度 n
    while (low <= high) {
        ll mid = low + (high - low) / 2;
        if (check(mid, s, m)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    cout << ans << "\n";
}

int main() {
    // 提高 I/O 效率
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}