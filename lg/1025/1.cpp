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
int dp[205][10];
void solve()
{
    int n, k;
    cin >> n >> k;
    // dp[i][j] = dp[i-1][j-1] + dp[i-j][j];
    F(n)
    dp[i][0] = dp[i][1] = 1;
    F3(i, 2, n)
    {
        F3(j, 2, k)
        {
            if (i >= j)
                dp[i][j] = dp[i - 1][j - 1] + dp[i - j][j];
            else
                break;
        }
    }
    cout << dp[n][k] << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}