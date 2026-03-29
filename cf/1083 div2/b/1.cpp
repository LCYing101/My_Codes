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

/* 定义全局变量 */
bool flag[35000]; //heshu
void pre()
{
    // 31623
    F3(i, 2, 31623)
    {
        if (flag[i])
            continue;
        for (int j = 2 * i; j <= 31623; j += i)
            flag[j] = 1;
    }
}
void solve()
{
    int x, ans = 1;
    cin >> x;
    int sq = sqrt(x);
    F3(i, 2, sq)
    {
        if (x % i || flag[i])
            continue;
        ans *= i;
        while (x % i == 0)
            x /= i;
    }
    cout << ans * x << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    pre();
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}