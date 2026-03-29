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

    int _out;
    cout << "? 1 2" << endl;
    cin >> _out;
    if (_out == 1)
    {
        cout << "! 1" << endl;
        return;
    }
    cout << "? 2 3" << endl;
    cin >> _out;
    if (_out == 1)
    {
        cout << "! 2" << endl;
        return;
    }
    cout << "? 1 3" << endl;
    cin >> _out;
    if (_out == 1)
    {
        cout << "! 3" << endl;
        return;
    }

    for (int k = 1; k <= n - 2; ++k)
    {
        int u = 2 + 2 * k;
        int v = 3 + 2 * k; // 最后一次 2n-1

        cout << "? " << u << ' ' << v << endl;
        cin >> _out;
        if (_out == 1)
        {
            cout << "! " << u << endl;
            return;
        }
    }
    cout << "! " << 2 * n << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
        solve();

    return 0;
}