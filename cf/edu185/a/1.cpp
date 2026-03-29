
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
int a[105][105];
/* 定义全局变量 */
int deal(int i, int j)
{
    int ans = a[i][j] + a[i - 1][j] + a[i + 1][j] + a[i][j - 1] + a[i][j + 1];
    return ans;
}
void solve()
{
    int n;
    cin >> n;
    F3(i, 1, n + 2)
    F3(j, 1, n + 2)
    a[i][j] = 0;
    F3(i, 1, n)
    F3(j, 1, n)
    a[i][j] = (i - 1) * n + j;
    ll _max = 0;
    F3(i, 1, n)
    {
        F3(j, 1, n)
        {
            ll _m = deal(i, j);
            if (_m > _max)
                _max = _m;
        }
    }
    cout << _max << endl;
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