#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 998244353;

struct Interval {
    int L, R, id;
};

void solve() {
    int n;
    if (!(cin >> n)) return;
    
    vector<int> X(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> X[i];
    }
    
    // 收集所有强制要求的区间，(0, N+1) 为兜底的全局大区间
    vector<Interval> S;
    S.push_back({0, n + 1, 0});
    
    for (int i = 1; i <= n; ++i) {
        if (X[i] != -1) {
            // 父节点必须在子节点的左侧（或其本身），否则属于非法限制
            if (X[i] >= i || X[i] < 0) {
                cout << 0 << "\n";
                return;
            }
            S.push_back({X[i], i, i});
        }
    }
    
    // 按左端点升序，若左端点相同则按右端点降序
    // 这样大的、包含外层的区间必然排在子区间的前面
    sort(S.begin(), S.end(), [](const Interval& a, const Interval& b) {
        if (a.L != b.L) return a.L < b.L;
        return a.R > b.R;
    });
    
    vector<int> parent(S.size(), -1);
    vector<vector<int>> children(S.size());
    vector<int> st;
    
    // 利用单调栈构建合法的区间嵌套树
    for (int i = 0; i < S.size(); ++i) {
        while (!st.empty() && S[st.back()].R <= S[i].L) {
            st.pop_back();
        }
        if (!st.empty()) {
            // 如果存在交叉而非完美包含，直接判为不合法
            if (S[i].R > S[st.back()].R) {
                cout << 0 << "\n";
                return;
            }
            parent[i] = st.back();
            children[st.back()].push_back(i);
        }
        st.push_back(i);
    }
    
    vector<long long> W(S.size(), 0);
    
    // 自底向上，利用单调栈 DP 处理所有的嵌套区间
    auto dfs = [&](auto& self, int u) -> void {
        // 先处理内部所有嵌套的子区间
        for (int v : children[u]) {
            self(self, v);
        }
        
        int L = S[u].L;
        int R = S[u].R;
        int max_size = R - L + 2; 
        
        // DP 状态：当前可用的右侧链大小 (栈深度) 对应的方案数
        vector<long long> dp(max_size, 0);
        dp[0] = 1; // 初始基准点深度为 0
        
        int curr = L;
        int child_idx = 0;
        
        // 遍历当前区间覆盖的步数（碰到子区间则整个打包跳过）
        while (curr < R - 1) {
            // 如果当前位置是一个已计算过的子区间的起点，直接进行 O(N) 宏观转移
            if (child_idx < children[u].size() && S[children[u][child_idx]].L == curr) {
                int v = children[u][child_idx];
                int next_i = S[v].R;
                long long w = W[v];
                
                vector<long long> next_dp(max_size, 0);
                for (int d = 0; d + 1 < max_size; ++d) {
                    next_dp[d + 1] = (dp[d] * w) % MOD;
                }
                dp = move(next_dp);
                curr = next_i;
                child_idx++;
            } else {
                // 没有特殊限制的常规节点：利用前缀和（后缀和）将常规的栈转移从 O(N^2) 降至 O(N)
                vector<long long> next_dp(max_size, 0);
                long long s = 0;
                for (int d = max_size - 1; d >= 0; --d) {
                    s = (s + dp[d]) % MOD;
                    if (d + 1 < max_size) {
                        next_dp[d + 1] = s;
                    }
                }
                dp = move(next_dp);
                curr++;
            }
        }
        
        long long total = 0;
        for (long long x : dp) {
            total = (total + x) % MOD;
        }
        W[u] = total;
    };
    
    dfs(dfs, 0);
    
    // S[0] 必然是全局最大区间 [0, N+1]
    cout << W[0] << "\n";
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