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
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
int n, all_num;
VVP a(maxn);
VI dis_sum(maxn), num(maxn, 0), ans(maxn);
// num代表i点(含)为根的子树的所有牛 数
/* 定义全局变量 */
void dfs(int u, int p) // 维护num dis_sum
{
    for (auto vv : a[u])
    {
        int &w = vv.second, &v = vv.first;
        if (v != p)
        {
            dfs(v, u);
            num[u] += num[v];
            dis_sum[u] += dis_sum[v] + num[v] * w;
        }
    }
}
void dfs_ans(int u, int p)
{
    for (auto vv : a[u])
    {
        int &w = vv.second, &v = vv.first;
        if (v != p)
        {
            ans[v] = ans[u] + w * (all_num - 2 * num[v]);
            dfs_ans(v, u);
        }
    }
}
void solve()
{
    cin >> n;
    int u, v, w;
    F(n) cin >> num[i], all_num += num[i];
    F(n - 1)
    {
        cin >> u >> v >> w;
        a[u].push_back({v, w}), a[v].push_back({u, w});
    }

    dfs(1, 0); // 以1为根
    ans[1] = dis_sum[1];

    dfs_ans(1, 0);
    int _min = ans[1];
    F(n)
    {
        _min = min(_min, ans[i]);
    }
    cout << _min << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}