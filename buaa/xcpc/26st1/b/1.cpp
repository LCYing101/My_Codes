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
int a[maxn],b[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    int even_cnt = 0;
    F(n)
    {
        cin >> a[i];
        if (a[i] % 2 == 0)
            even_cnt++;
    }
    F(n) cin >> b[i];
    if (even_cnt > 1)
    {
        cout << 0 << endl;
        return;
    }
    if (even_cnt == 1)
    {
        int _min = INF;
        F(n)
        {
            if (a[i] % 2)
                _min = min(_min, b[i]);
        }
        cout << _min << endl;
    }
    else
    {
        sort(b + 1, b + n + 1);
        cout << b[1] + b[2] << endl;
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