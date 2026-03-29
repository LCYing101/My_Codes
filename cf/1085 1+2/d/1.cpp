#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 5e5 + 5;

/* 定义全局变量 */
int dp[maxn], n, k;
void dfs(int u, int p, VVI &a)
{
    if (a[u].size() == 1)
    {
        dp[u] = 0;
        return;
    }
    for (auto &v : a[u])
    {
        if (v == p)
            continue;
        dfs(v, u, a);
    }

    int _min1 = INF, _min2 = INF;
    for (auto &v : a[u])
    {
        if (dp[v] < _min1)
            swap(_min1, _min2), _min1 = dp[v];
        else if (dp[v] < _min2)
            _min2 = dp[v];
    }
    if (_min1 + _min2 <= k - 1)
        dp[u] = 0;
    else
        dp[u] = _min1 + 1;
}
void solve()
{
    int rt;
    cin >> n >> k >> rt;
    F(n)
    dp[i] = INF;
    VVI a(n + 1);
    int tmp1, tmp2;
    F(n - 1)
    {
        cin >> tmp1 >> tmp2;
        a[tmp1].emplace_back(tmp2), a[tmp2].emplace_back(tmp1);
    }
    dfs(rt, 0, a);
    if (dp[rt] == 0)
        cout << "YES\n";
    else
        cout << "NO\n";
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