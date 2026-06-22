#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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
struct garbage
{
    int t, f, h;
} g[200];
int dp[1005][1005];
bool cmp(garbage a, garbage b)
{
    return a.t < b.t;
}
void solve()
{
    int dep, n;
    cin >> dep >> n;
    F(n)
    cin >> g[i].t >> g[i].f >> g[i].h;
    sort(g + 1, g + n + 1, cmp);

    dp[0][0] = 10;
    F3(i, 1, dep - 1)
    dp[0][i] = -1;
    // 0还活着 -1不存在
    F3(i, 1, n)
    {
        int dur_time = g[i].t - g[i - 1].t;
        F3(j, 0, dep - 1)
        {
            // 初始化为不存在 只能转移到这个状态
            dp[i][j] = -1;
            // 用来吃 或者爬出去
            if (dp[i - 1][j] >= dur_time)
            {
                dp[i][j] = max(dp[i][j], dp[i - 1][j] - dur_time + g[i].f);
                if (j + g[i].h >= dep)
                {
                    cout << g[i].t << endl;
                    return;
                }
            }
            // 用来搭高
            if (j >= g[i].h && dp[i - 1][j - g[i].h] >= dur_time)
                dp[i][j] = max(dp[i][j], dp[i - 1][j - g[i].h] - dur_time);
        }
    }

    int ans = 0;
    F3(i, 0, n)
    {
        if (dp[i][0] >= 0)
            ans = max(ans, dp[i][0] + g[i].t);
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}