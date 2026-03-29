#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n + 2, vector<int>(m + 2)), dps(n + 2, vector<int>(m + 2)), dpt(n + 2, vector<int>(m + 2));
    F3(i, 1, n)
    F3(j, 1, m)
    cin >> a[i][j];
    F3(i, 1, n)
    {
        F3(j, 1, m)
        {
            dps[i][j] = max(dps[i - 1][j], dps[i][j - 1]) + a[i][j];
        }
    }
    rof(i, n, 1)
    {
        rof(j, m, 1)
        {
            dpt[i][j] = max(dpt[i + 1][j], dpt[i][j + 1]) + a[i][j];
        }
    }
    int ans = INF;
    F3(i, 1, n)
    F3(j, 1, m)
    ans = min(ans, dps[i][j] + dpt[i][j] - 3 * a[i][j]);
    cout << ans << endl;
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