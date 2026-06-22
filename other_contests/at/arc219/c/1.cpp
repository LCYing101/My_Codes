#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll,ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u,v) make_pair(u,v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
    
const int maxn = 2e5 + 5;

void solve() {
    long long H, W, N;
    if (!(cin >> H >> W >> N)) return;
    vector<pair<long long, long long>> doors(N);
    for (int i = 0; i < N; ++i) {
        cin >> doors[i].first >> doors[i].second;
    }
    sort(doors.begin(), doors.end());

    long long ans_no_cross = 0;
    long long base_cost = 0;
    vector<long long> deltas; // 记录每层贯穿的额外代价

    for (int i = 0; i < N; ) {
        int j = i;
        vector<long long> cols;
        // 收集同一层的所有门
        while (j < N && doors[j].first == doors[i].first) {
            cols.push_back(doors[j].second);
            j++;
        }
        
        long long k = cols.size();
        long long L = cols.back() - 1;        
        long long R = W - cols.front();       
        
        long long cost_L = 2 * L;
        long long cost_R = 2 * R;
        long long M = min(cost_L, cost_R);
        for (int m = 0; m < k - 1; ++m) {
            long long split_cost = 2 * (cols[m] - 1) + 2 * (W - cols[m+1]);
            M = min(M, split_cost);
        }
        
        ans_no_cross += cost_L;              
        base_cost += M;                       
        deltas.push_back((W - 1) - M);        
        
        i = j;
    }

    deltas.push_back(W - 1);
    deltas.push_back(W - 1); 
    sort(deltas.begin(), deltas.end());
    
    long long ans_cross = 4e18;
    long long current_delta_sum = 0;
    
    // 枚举贯穿的次数 (必须是偶数次，且至少2次)
    for (size_t idx = 0; idx < deltas.size(); ++idx) {
        current_delta_sum += deltas[idx];
        if ((idx + 1) % 2 == 0) {
            ans_cross = min(ans_cross, base_cost + current_delta_sum);
        }
    }
    cout << min(ans_no_cross, ans_cross) << "\n";
}

signed main() {
    // 优化 I/O 速度
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}