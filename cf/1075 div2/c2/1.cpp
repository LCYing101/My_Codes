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
void solve()
{
    int n;
    cin >> n;
    if ((n - 2) % 2 == 0)
    {
        cout << -1 << endl;
        // cout << n << ' ';
        // int p = (n - 2) / 2;
        // F3(i, 1, p)
        // {
        //     cout << 2 * i + 1 << ' ' << 2 * i << ' ';
        // }
        // cout << 1 << endl;
    }
    else
    {
        int p = (n - 2) / 2;
        cout << n-1 << ' ';
        F3(i, 1, p)
        {
            cout << 2 * i + 1 << ' ' << 2 * i << ' ';
        }
        cout << n << ' ' << 1 << endl;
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