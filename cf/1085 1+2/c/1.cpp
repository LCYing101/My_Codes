#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    long long h;
    cin >> n >> h;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    // 第一步：预处理在各种前缀中放置 1 个排水管的初始代价（未排出的方块数）
    vector<long long> L_cost(n + 1, 0);
    for (int c = 1; c <= n; ++c) {
        long long mx = 0;
        for (int k = c; k >= 1; --k) {
            mx = max(mx, a[k]);
            L_cost[c] += mx;
        }
    }

    // 逐步构建 LeftCost[s]，表示前缀 1...s 的最小未排出方块数
    vector<long long> LeftCost(n + 2, 0);
    vector<long long> V(n + 1, 0);
    vector<long long> M(n + 1, 0);
    for (int c = 1; c <= n; ++c) {
        V[c] = L_cost[c];
        M[c] = a[c];
    }
    LeftCost[0] = 0;
    LeftCost[1] = V[1];
    for (int s = 1; s < n; ++s) {
        for (int c = 1; c <= s; ++c) {
            M[c] = max(M[c], a[s + 1]);
            V[c] += M[c];
        }
        long long min_val = V[1];
        for (int c = 2; c <= s + 1; ++c) {
            min_val = min(min_val, V[c]);
        }
        LeftCost[s + 1] = min_val;
    }

    // 第二步：预处理在各种后缀中放置 1 个排水管的初始代价
    vector<long long> R_cost_right(n + 2, 0);
    for (int c = n; c >= 1; --c) {
        long long mx = 0;
        for (int k = c; k <= n; ++k) {
            mx = max(mx, a[k]);
            R_cost_right[c] += mx;
        }
    }

    // 逐步构建 RightCost[s]，表示后缀 s...n 的最小未排出方块数
    vector<long long> RightCost(n + 2, 0);
    vector<long long> V_r(n + 1, 0);
    vector<long long> M_r(n + 1, 0);
    for (int c = 1; c <= n; ++c) {
        V_r[c] = R_cost_right[c];
        M_r[c] = a[c];
    }
    RightCost[n + 1] = 0;
    RightCost[n] = V_r[n];
    for (int s = n; s > 1; --s) {
        for (int c = n; c >= s; --c) {
            M_r[c] = max(M_r[c], a[s - 1]);
            V_r[c] += M_r[c];
        }
        long long min_val = V_r[n];
        for (int c = n - 1; c >= s - 1; --c) {
            min_val = min(min_val, V_r[c]);
        }
        RightCost[s - 1] = min_val;
    }

    // 第三步：枚举所有分割点，寻找能得到绝对最小未排出方块数的左右组合
    long long min_sum = -1;
    for (int s = 0; s <= n; ++s) {
        long long cur = LeftCost[s] + RightCost[s + 1];
        if (min_sum == -1 || cur < min_sum) {
            min_sum = cur;
        }
    }

    // 收集到的总水量 = 网格总面积 - 最优情况下未排出的方块数（泥土 + 死水）
    long long ans = h * n - min_sum;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}