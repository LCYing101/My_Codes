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
void solve()
{
    int n;
    cin >> n;
    if (n % 2)
    {
        //(n-2)/2 (n-1)/2 1 1
        cout << (n - 2) / 2 << ' ' << (n - 1) / 2 << ' ' << 1 << ' ' << 1 << endl;
    }
    else if (n % 4 == 0)
    {
        F(4) cout << n / 4 << ' ';
        cout << endl;
    }
    else
    {
        // 6 10 14  4k-2
        // 2k-1 2k-3  1 1
        int k = (n + 2) / 4;
        cout << 2 * k - 1 << ' ' << 2 * k - 3 << ' ' << 1 << ' ' << 1 << endl;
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