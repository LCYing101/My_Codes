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
int dp[3][maxn];
void solve()
{
    int n;
    cin >> n;
    string s1, s2;
    cin >> s1 >> s2;
    if (n == 1)
    {
        cout << (s1[0] != s2[0]) << "\n";
        return;
    }
    int dp_i2 = 0;
    int dp_i1 = (s1[0] != s2[0]);

    int dp_i = dp_i1;
    for (int i = 1; i < n; ++i)
    {
        int cv = (s1[i] != s2[i]);
        int o1 = dp_i1 + cv;
        int ch = (s1[i - 1] != s1[i]) + (s2[i - 1] != s2[i]);
        int o2 = dp_i2 + ch;

        dp_i = min(o1, o2);
        dp_i2 = dp_i1;
        dp_i1 = dp_i;
    }

    cout << dp_i << "\n";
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