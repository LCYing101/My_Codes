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
int dp[30005];
void solve()
{
    int n, m;
    cin >> n >> m;
    // n -> m
    if (m <= n)
    {
        cout << n - m << endl;
        return;
    }

    F3(i, 0, 20000)
    dp[i] = INF;
    int cnt = 0;
    for (int i = 1; i < n; i++)
    {
        dp[i] = n - i;
    }
    for (int i = n; i <= 20000; i *= 2)
    {
        dp[i] = cnt++;
    }
    // 1 -> 10 10times
    // 考虑dp 次方肯定最优
    for (int r = n; r * 2 <= 20000; r *= 2)
    {
        //[r,r*2]
        for (int j = r * 2 - 1; j > r; j--)
        {
            dp[j] = dp[j + 1] + 1;
            if (j % 2 == 0)
                dp[j] = min(dp[j], dp[j / 2] + 1);
        }
    }
    cout << dp[m] << endl;
    // F3(i,1,2*m)
    // cout << i << ' ';
    // cout << endl;
    // F3(i,1,2*m)
    // cout << dp[i] << ' ';
    // cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}