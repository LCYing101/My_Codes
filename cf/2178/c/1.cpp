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
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), fpre(n + 1, 0), dp(n + 1);
    F(n) cin >> a[i];
    F(n)
    fpre[i] = fpre[i - 1] - a[i];
    int ans = fpre[n] - fpre[1];
    // 如果留中间 在前面是有正有负
    //^---
    //+...-...+...-... … ^------
    //+开始 有正有负 后全-
    // dp[1]=a[1] dp[i] = dp[i-1]+abs(a[i])
    dp[1] = a[1];
    F3(i, 2, n)
    dp[i] = dp[i - 1] + abs(a[i]);
    F3(i, 2, n)
    {
        ans = max(ans, dp[i-1] + fpre[n] - fpre[i]);
    }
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