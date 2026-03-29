// 60pts 满分要高精度乘法 加法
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
int dp[50][10];
/* 定义全局变量 */
int num(int l, int r, string &s)
{
    int ret = 0;
    F3(i, l, r)
    {
        ret *= 10, ret += s[i] - '0';
    }
    return ret;
}
void solve()
{
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    s = "#" + s;
    F3(i, 1, n)
    dp[i][0] = num(1, i, s);
    F3(i, 1, n)
    {
        F3(j, 1, min(i - 1, k))
        {
            F3(d, j, i - 1)
            {
                dp[i][j] = max(dp[i][j], dp[d][j - 1] * num(d + 1, i, s));
            }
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