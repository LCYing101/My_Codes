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

const int maxn = 1e6 + 5;
int n;
VVI a(maxn);
VI dep_sum(maxn), _size(maxn, 1), ans(maxn);
/* 定义全局变量 */
void dfs(int u, int p, int d)
{
    for (auto v : a[u])
    {
        if (v != p)
        {
            dfs(v, u, d + 1);
            dep_sum[u] += dep_sum[v] + d + 1;
            _size[u] += _size[v];
        }
    }
}
void dfs_ans(int u, int p)
{
    for (auto v : a[u])
    {
        if (v != p)
        {
            ans[v] = ans[u] - _size[v] + (n - _size[v]);
            dfs_ans(v, u);
        }
    }
}
void solve()
{
    cin >> n;
    int u, v;
    F(n - 1)
    {
        cin >> u >> v;
        a[u].emplace_back(v), a[v].emplace_back(u);
    }
    dfs(1, 0, 0); // 以1为根
    ans[1] = dep_sum[1];
    dfs_ans(1, 0); 
    int _max = -1, id = -1;
    F3(i, 1, n)
    {
        if (ans[i] > _max)
        {
            id = i;
            _max = ans[i];
        }
    }
    cout << id << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}