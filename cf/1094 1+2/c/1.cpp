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
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1);
    F(n) cin >> a[i];
    VI b = a;
    sort(b.begin() + 1, b.end());
    int c = b[(n + 1) / 2];
    VI pre1(n + 1), pre2(n + 1), pre3(n + 1), f(n + 1, -INF);
    f[0] = 0;
    F3(i, 1, n)
    {
        pre1[i] = pre1[i - 1], pre2[i] = pre2[i - 1], pre3[i] = pre3[i - 1];
        if (a[i] < c)
            pre1[i]++;
        else if (a[i] == c)
            pre2[i]++;
        else
            pre3[i]++;
    }
    F3(i, 1, n)
    {
        F3(j, 0, i - 1)
        {
            // f[i] = max(f[j])+1  ([j+1,i]是合法区间 and f[j]合法 and i-j是奇数)
            // 需要保证区间长度的奇偶性！
            if (f[j] == -INF || (i - j) % 2 == 0)
                continue;
            int aa = pre1[i] - pre1[j], bb = pre2[i] - pre2[j], cc = pre3[i] - pre3[j];
            if (aa + bb > cc && cc + bb > aa)
                f[i] = max(f[i], f[j] + 1);
        }
    }
    cout << f[n] << endl;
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