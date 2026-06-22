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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1), bd(n + 1);
    F(n) cin >> a[i];
    sort(a.begin() + 1, a.end());
    F3(i, 3, n)
    {
        if (a[i - 2] + a[i - 1] <= a[i])
            bd[i] = 1;
        // 从上一个起点(1或上一个1) 到
    }
    VI ans(n + 1);
    int ctu = 0, crt = 0;
    F3(i, 1, n)
    {
        if (bd[i])
        {
            ctu = 1, crt = a[i];
            continue;
        }
        ctu++, crt += a[i];
        if (ctu >= 3)
            ans[ctu] = max(ans[ctu], crt);
    }
    F3(i, 1, n)
    {
        cout << ans[i] << ' ';
    }
    cout << endl;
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