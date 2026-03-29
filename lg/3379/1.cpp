#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 5e5 + 5;
int dep[maxn], up[maxn][25];
VVI a(maxn);
/* 定义全局变量 */
// 预处理
void dfs(int u, int p, int d)
{
    dep[u] = d;
    up[u][0] = p;
    for (int i = 1; i <= 20; i++)
    {
        up[u][i] = up[up[u][i - 1]][i - 1];
    }
    for (auto v : a[u])
        if (v != p)
            dfs(v, u, d + 1);
}
int get_lca(int u, int v)
{
    // u深
    if (dep[u] < dep[v])
        swap(u, v);
    // 跳到同一层
    rof(i, 20, 0)
    {
        if (dep[u] - (1 << i) >= dep[v])
            u = up[u][i];
    }
    if (u == v)
        return u;
    rof(i, 20, 0)
    {
        if (up[u][i] != up[v][i])
            u = up[u][i], v = up[v][i];
    }
    return up[u][0];
}
void add2(int u, int v)
{
    a[u].emplace_back(v), a[v].emplace_back(u);
}
void solve()
{
    int n, m, s;
    cin >> n >> m >> s;
    int uu, vv;
    F(n - 1)
    {
        cin >> uu >> vv;
        add2(uu, vv);
    }
    dfs(s, 0, 1);
    F(m)
    {
        cin >> uu >> vv;
        cout << get_lca(uu, vv) << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}