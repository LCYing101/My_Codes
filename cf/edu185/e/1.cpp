#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    
    while (T--) {
        int n, m;
        cin >> n >> m;
        
        vector<int> maxL(n + 2, 0);           // maxL[r] = 最大 l 使得存在约束 (l,r)
        for (int i = 0; i < m; ++i) {
            int l, r;
            cin >> l >> r;
            maxL[r] = max(maxL[r], l);
        }
        
        vector<long long> dp(n + 2, 0);
        dp[0] = 1;                            // 长度为 0 的方案数
        int cur = 0;                          // 当前生效的最严格的左端点（单调不减）
        
        for (int i = 1; i <= n; ++i) {
            cur = max(cur, maxL[i]);         // 更新最严格的约束左端点
            
            // 正常情况：每个位置都有 2 种选择
            dp[i] = dp[i - 1] * 2 % MOD;
            
            // 如果当前有约束要求 [cur, i] 不能全相同
            // 则减去从 cur 开始一直保持同一字符的两种非法方案
            if (cur <= i) {
                long long bad = dp[cur - 1] * 2 % MOD;   // 两种颜色（全 0 或全 1）
                dp[i] = (dp[i] - bad + MOD) % MOD;
            }
        }
        cout << dp[n] << '\n';
    }
    return 0;
}