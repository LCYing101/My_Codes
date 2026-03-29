#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
int n, k, ans, sz[maxn];
/* 定义全局变量 */
void dfs(int s, int fa,const vector<vector<int>>& a)
{
    for (int i : a[s])
    {
        if (i == fa)
            continue;
        dfs(i, s, a);
        sz[s] += sz[i];
    }
}
void solve()
{
    ans = 0;
    cin >> n >> k;
    vector<vector<int>> a(n + 20);
    F(n) sz[i] = 1;
    int u, v;
    F(n - 1)
    {
        cin >> u >> v;
        a[u].push_back(v), a[v].push_back(u);
    }
    dfs(1, -1, a);
    F3(i, 1, n)
    {
        if (n - sz[i] >= k)
            ans += sz[i];
        if (sz[i] >= k)
            ans += n - sz[i];
    }
    cout << ans + n << endl;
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