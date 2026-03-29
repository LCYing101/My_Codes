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
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1), bat(n + 1);
    F(n) cin >> a[i], bat[a[i]]++;
    //  2+m个k-1 换m个k
    int debt = 0;
    rof(i, n, 1)
    {
        if (!bat[i] && !debt)
            continue;
        // 先还之前的debt
        if (debt && bat[i])
        {
            int dt = min(debt, bat[i]);
            debt -= dt, bat[i] -= dt;
        }
        // 如果当前奇数 多加一次
        if (bat[i] % 2)
            debt++;
        // 下一层多要两个作为垫底1
        if (debt)
            debt += 2;
    }
    if (debt > 0)
        cout << "NO\n";
    else
        cout << "YES\n";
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