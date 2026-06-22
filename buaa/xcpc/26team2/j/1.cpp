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
int n, m;
void solve()
{
    cin >> n >> m;
    VI a(n + 1);
    // 特判

    int l = 0, r = 0;
    int tmp = 0;
    // 左边买不起 右边买得起
    F(n)
    {
        cin >> a[i], r += a[i];
        if (!a[i])
            tmp++;
    }

    if (tmp > m)
    {
        cout << "Impossible" << endl;
        return;
    }
    if (m == n)
    {
        cout << "Richman\n";
        return;
    }
    m -= tmp;
    int min_rest = INF, ans = 0;
    F3(i, 1, n)
    {
        if (a[i] > 0)
        {
            if (m == 0)
            {
                min_rest = min(min_rest, a[i]);
            }
            else
            {
                ans += a[i], m--;
            }
        }
    }
    if (min_rest != INF)
        ans += min_rest - 1;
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