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
/* 定义全局变量 */
ll x, y, k;
bool check(ll m)
{ // m是第k个
    ll ret = k - 1;
    F(x)
    {
        ret += ret / (y - 1);
    }
    return ret > m - 1;
}
void solve()
{
    cin >> x >> y >> k;
    if (y == 1)
    {
        cout << -1 << endl;
        return;
    }
    ///
    ll len = 1e12;
    F(x)
    len -= len / y;
    if (len < k)
    {
        cout << -1 << endl;
        return;
    }
    //
    ll l = 1, r = 1e12, mid, ans;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        if (check(mid))
        {
            l = mid + 1, ans = mid;
        }
        else
        {
            r = mid - 1;
        }
    }
    cout<< l << endl;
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