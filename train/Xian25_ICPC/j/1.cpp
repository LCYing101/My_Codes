#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 3e5 + 5;
int n, m;
int cost[maxn], fa[maxn], dep[maxn]; // 买节点i所需的最少花费
int c_idx[maxn][3];                  // 记录每个非叶子节点花费最少的两个子树节点
/* 定义全局变量 */

void dfs(int u, int father, VVI &a)
{
    if (a[u].size() == 1)
    {
        return;
    }
    int _min1 = INF, _min2 = INF;
    for (auto &v : a[u])
    {
        if (v == father)
            continue;
        fa[v] = u;
        dfs(v, u, a);
        if (cost[v] < _min1)
        {
            swap(_min1, _min2), _min1 = cost[v];
            swap(c_idx[u][1], c_idx[u][2]), c_idx[u][1] = v;
        }
        else if (cost[v] < _min2)
            _min2 = cost[v], c_idx[u][2] = v;
    }
    cost[u] = min(_min1 + _min2, cost[u]);
}
void query(int x, int y, int &ans, VVI &a)
{
    // 已知合法 从x跳到y 所需花费
    int f = fa[x];
    if (x == y)
        return;
    if (x == c_idx[f][1])
    {
        ans += cost[c_idx[f][2]];
        query(f, y, ans, a);
    }
    else
    {
        ans += cost[c_idx[f][1]];
        query(f, y, ans, a);
    }
}
void solve()
{
    cin >> n >> m;
    VVI a(n + 1);
    F(n) cin >> cost[i], c_idx[i][1] = c_idx[i][2] = -1;
    int tmpu, tmpv;
    F(n - 1)
    {
        cin >> tmpu >> tmpv;
        a[tmpu].emplace_back(tmpv), a[tmpv].emplace_back(tmpu);
    }
    // main
    dfs(1, 0, a);
    //
    int x, y;
    F(m)
    {
        cin >> x >> y;
        int tmp = fa[x];
        bool find = 0;
        while (tmp != 0)
        {
            if (tmp == y)
            {
                find = 1;
                break;
            }
            tmp = fa[tmp];
        }
        if (!find)
        {
            cout << -1 << endl;
            continue;
        }
        int ans = 0;
        query(x, y, ans, a);
        cout << ans << endl;
    }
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