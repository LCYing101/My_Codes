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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
int w[maxn], fa[maxn], sz[maxn], sum[maxn], dp[maxn];
int ans = 0, cnt = 0;
void dfs(int u, VVI &a)
{
    for (auto &v : a[u])
    {
        dfs(v, a);
        sum[u] += sum[v];
        sz[u] += sz[v];
    }
    // u的两个孩子v1 v2
    // 选哪个都不会影响其内部顺序 选v1额外贡献为sz[v1]*sum[v2]
    // 选v2额外贡献为sz[v2] * sum[v1]
}
bool cmp(int aa, int bb)
{
    return sz[aa] * sum[bb] > sz[bb] * sum[aa];
}
void dfs2(int u, VVI &a)
{
    ans += (++cnt) * w[u];
    for (auto &v : a[u])
    {
        dfs2(v, a);
    }
}
void solve()
{
    int n;
    cin >> n;
    F(n)
    sz[i] = 1;
    VVI a(n + 1);
    F(n)
    cin >> w[i], sum[i] = w[i];
    F3(i, 2, n)
    {
        cin >> fa[i];
        a[fa[i]].emplace_back(i);
    }
    dfs(1, a);
    F3(i, 1, n)
    {
        if (!a[i].empty())
            sort(a[i].begin(), a[i].end(), cmp);
    }
    dfs2(1, a);
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}
