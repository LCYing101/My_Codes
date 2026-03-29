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
int a[maxn], n;
/* 定义全局变量 */
bool check(int m)
{
    // a[2~n] %后变a[1]
    if (a[2] - a[1] < m)
        return 0;
    return 1;
}
void solve()
{
    cin >> n;
    F(n) cin >> a[i];
    sort(a + 1, a + n + 1);
    // F(n) cout << a[i] <<' ';
    int l = a[1], r = a[2] - 1, mid, ans = a[1];
    while (l <= r)
    {
        int mid = mid(l, r);
        if (check(mid))
            l = mid + 1, ans = mid;
        else
            r = mid - 1;
    }
    cout << ans << endl;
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