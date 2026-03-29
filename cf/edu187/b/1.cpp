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

const int maxn = 2e5 + 5;
bool flag[200];
/* 定义全局变量 */
int calc_F(int x)
{
    int ret = 0;
    while (x > 0)
        ret += x % 10, x /= 10;
    return ret;
}
bool _cmp(int a, int b)
{
    return a > b;
}
void solve()
{
    ll x;
    cin >> x;
    int K = calc_F(x);
    if (K <= 9)
    {
        cout << 0 << endl;
        return;
    }
    VI lw;
    while (x > 0)
    {
        if (x / 10)
            lw.emplace_back(x % 10);
        else
            lw.emplace_back(x % 10 - 1);
        x /= 10;
    }
    sort(lw.begin(), lw.end(),_cmp);
    F3(i, 0, lw.size() - 1)
    {
        K -= lw[i];
        if (K < 10)
        {
            cout << i+1 << endl;
            return;
        }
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