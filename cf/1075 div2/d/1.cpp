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
#define MOD 1000000007
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, c;
    string s;
    cin >> n >> c >> s;
    s = '#' + s;
    F3(i, 2, n) //贪心提取公因式
    {
        if (s[i] == '1')
            c /= __gcd(2ll, c);
        else
            c /= __gcd(c, i - 1);
    }
    if (c == 1 || s[1] != '1' || s[n] != '1')
    {
        cout << -1 << endl;
        return;
    }
    int ans = 1;
    F3(i, 2, n)
    {

        if (s[i] == '0')
        {
            ans = ans * (i - 1) % MOD;
            continue;
        }
        else
        {
            ans = ans * 2 % MOD;
        }
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    a[0] = 1;
    F(maxn - 5)
    a[i] = a[i - 1] * i % MOD;
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}