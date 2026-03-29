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
const int _maxn = 2e5 + 5;
int a[_maxn], b[_maxn], dp[_maxn][2];
/* 定义全局变量 */
ll _max(ll a, ll b)
{
    return a > b ? a : b;
}
ll _max(ll a, ll b, ll c)
{
    if (a >= b && a >= c)
        return a;
    if (b >= a && b >= c)
        return b;
    return c;
}
void solve()
{
    int n, k;
    cin >> n >> k;
    F(n)
    dp[i][0] = dp[i][1] = 0;
    F(n) cin >> a[i];
    F(n) cin >> b[i];
    if (k % 2 == 0)
    {
        // 直接找原串l r
        int ans = a[1];
        dp[1][0] = a[1]; // dp[i] i为右端点
        F3(i, 2, n)
        {
            dp[i][0] = _max(dp[i - 1][0] + a[i], a[i]);
            ans = _max(dp[i][0], ans);
        }
        cout << ans << endl;
        return;
    }
    else
    {
        // 考虑01
        int ans = _max(a[1],a[1]+b[1]);
        dp[1][0] = a[1], dp[1][1] = a[1] + b[1];
        F3(i, 2, n)
        {
            dp[i][0] = _max(dp[i - 1][0] + a[i], a[i]);
            int tmp1 = dp[i - 1][0] + a[i] + b[i], tmp2 = dp[i - 1][1] + a[i], tmp3 = a[i] + b[i];
            // if(tmp1>=tmp2 && tmp1 >= tmp3) dp[i][1] = tmp1;
            // else if(tmp2 >= tmp1 && tmp2 > tmp3) dp[i][1] = tmp2;
            // else dp[i][1] = tmp3;
            dp[i][1] = _max(tmp1, tmp2, tmp3);
            // cout << "i=" << i << ' ' << dp[i][0] << ' ' << dp[i][1] << endl;
            ans = _max(dp[i][1], ans);
        }
        cout << ans << endl;
        return;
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