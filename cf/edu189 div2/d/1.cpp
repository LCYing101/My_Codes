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
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
    
const int maxn = 2e5 + 5;

/* 定义全局变量 */
// 计算 [0, x] 内满足 P(k) = 0 的数量
long long f0(long long x) {
    if (x < 0) return 0;
    return (1 + (x + 1) / 4) % MOD;
}

// 计算 [0, x] 内满足 P(k) = 1 的数量
long long f1(long long x) {
    if (x < 1) return 0;
    return ((x + 3) / 4) % MOD;
}

void solve() {
    long long n, x;
    cin >> n >> x;
    long long c0_L = (f0(x - 1) - f0(-1) + MOD) % MOD;
    long long c1_L = (f1(x - 1) - f1(-1) + MOD) % MOD;
    long long c0_R = (f0(n) - f0(x - 1) + MOD) % MOD;
    long long c1_R = (f1(n) - f1(x - 1) + MOD) % MOD;
    long long ans = (c0_L * c0_R) % MOD;
    ans = (ans + c1_L * c1_R) % MOD;
    
    cout << ans << "\n";
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}