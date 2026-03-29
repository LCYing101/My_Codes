#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }
    
    // cost[i][k] = 第 i 行选长度 k 的代价（0-based）
    vector<vector<int>> cost(N, vector<int>(N + 1, 0));
    
    for (int i = 0; i < N; ++i) {
        int blacks = 0;
        for (int j = 0; j < N; ++j) {
            blacks += (S[i][j] == '#');
            cost[i][j + 1] = blacks;           // 前缀要改成白的代价
        }
        int whites = 0;
        for (int j = N - 1; j >= 0; --j) {
            whites += (S[i][j] == '.');
            cost[i][j] += whites;              // 后缀要改成黑的代价
        }
    }
    
    const int INF = 2e9;
    vector<int> dp_prev(N + 1, INF);
    vector<int> dp_curr(N + 1, INF);
    
    // 初始：第 0 行之前，上一行长度可以看作 N
    dp_prev[N] = 0;
    
    deque<int> dq;  // 维护 j 的单调递增队列（dp 值递增）
    
    for (int i = 0; i < N; ++i) {
        // 清空队列，为当前行准备
        dq.clear();
        
        // 从大到小扫描 j（因为 j >= k）
        for (int j = N; j >= 0; --j) {
            // 1. 维护队列：队首是 j 最大（最右），dp_prev[j] 最小
            while (!dq.empty() && dp_prev[dq.back()] >= dp_prev[j]) {
                dq.pop_back();
            }
            dq.push_back(j);
            
            // 2. 移除过期的（j < 当前要用的最小 k，但这里我们反向扫描）
            //    因为我们从大到小，队首一定是合法的最大 j
            
            // 3. 当前可以给的所有 k <= j 的最小值就是队首
            //    但我们需要为每个 k 找 min_{j>=k} dp_prev[j]
            //    → 当处理到某个 k 时，队首就是答案（因为 j 从大到小入队）
            
            // 实际：我们反向遍历 j，顺便为 k = j 赋值
            while (!dq.empty() && dq.front() < j) {  // 其实这里不需要，因为我们控制了顺序
                dq.pop_front();
            }
            
            if (!dq.empty()) {
                int min_val = dp_prev[dq.front()];
                if (min_val < INF) {
                    dp_curr[j] = min_val + cost[i][j];
                }
            }
        }
        
        // 更清晰的写法：正向扫描 k，从小到大维护窗口最小
        // 但这里我们用反向更直观匹配题目（长度非增）
        
        // 交换 dp
        dp_prev.swap(dp_curr);
        fill(dp_curr.begin(), dp_curr.end(), INF);
    }
    
    int ans = INF;
    for (int len = 0; len <= N; ++len) {
        ans = min(ans, dp_prev[len]);
    }
    cout << ans << endl;
    
    return 0;
}