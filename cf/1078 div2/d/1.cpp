#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

typedef long long ll;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    ll S = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> grid[i][j];
            S += grid[i][j];
        }
    }

    // 预计算每行的前缀和
    vector<vector<int>> P(n, vector<int>(m + 1, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            P[i][j + 1] = P[i][j] + grid[i][j];
        }
    }

    // dp[i][j] 表示从 (i,j) 到 (n,m) 路径上方 1 的数量范围
    vector<vector<int>> dp_min(n + 1, vector<int>(m + 1, 1e9));
    vector<vector<int>> dp_max(n + 1, vector<int>(m + 1, -1e9));

    dp_min[n][m] = dp_max[n][m] = 0;

    for (int i = n; i >= 0; --i) {
        for (int j = m; j >= 0; --j) {
            if (i == n && j == m) continue;
            // 尝试向右移动
            if (j + 1 <= m) {
                dp_min[i][j] = min(dp_min[i][j], dp_min[i][j + 1]);
                dp_max[i][j] = max(dp_max[i][j], dp_max[i][j + 1]);
            }
            // 尝试向下移动
            if (i + 1 <= n) {
                dp_min[i][j] = min(dp_min[i][j], dp_min[i + 1][j] + P[i][j]);
                dp_max[i][j] = max(dp_max[i][j], dp_max[i + 1][j] + P[i][j]);
            }
        }
    }

    // 找到最接近 S/2 的 a
    int amin = dp_min[0][0], amax = dp_max[0][0];
    int target_a;
    if (S / 2 <= amin) target_a = amin;
    else if (S / 2 >= amax) target_a = amax;
    else target_a = S / 2;

    // 如果 S/2 和 S/2 + 1 都在范围内，比较乘积
    ll best_prod = (ll)target_a * (S - target_a);
    if (target_a + 1 <= amax) {
        ll next_prod = (ll)(target_a + 1) * (S - (target_a + 1));
        if (next_prod > best_prod) {
            target_a = target_a + 1;
            best_prod = next_prod;
        }
    }

    cout << best_prod << "\n";

    // 构造路径
    string path = "";
    int cur_i = 0, cur_j = 0;
    int current_target = target_a;
    while (cur_i < n || cur_j < m) {
        // 优先尝试向右
        if (cur_j + 1 <= m && current_target >= dp_min[cur_i][cur_j + 1] && current_target <= dp_max[cur_i][cur_j + 1]) {
            path += 'R';
            cur_j++;
        } else {
            // 必须向下
            path += 'D';
            current_target -= P[cur_i][cur_j];
            cur_i++;
        }
    }
    cout << path << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}