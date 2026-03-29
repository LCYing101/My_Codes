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
    int n, m, k;
    cin >> n >> m >> k;
    if (k - 1 > n - k)
        k = n + 1 - k;
    int l = 0, r = 0, ans = -1;
    // l<=k-1 r<=n-k
    //  ans = l+r+1 l<=r l+2*r-1<=m
    while (1)
    {
        if (l == r || l == k - 1)
        {
            if (r < n - k)
                r++;
        }
        else
        {
            if (l < k - 1)
                l++;
        }
        if (l + 2 * r - 1 > m)
            break;
        if (l == k - 1 && r == n - k)
        {
            cout << n << endl;
            return;
        }
        ans = max(ans, l + r + 1);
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