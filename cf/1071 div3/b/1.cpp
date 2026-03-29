#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
// #define abs(a) (a > 0 ? a : -a)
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
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 5);
    F(n) cin >> a[i];
    int asum = 0, ans;
    F(n - 1)
    asum += abs(a[i + 1] - a[i]);
    ans = min(asum - abs(a[2]-a[1]), asum - abs(a[n]-a[n-1]));
    F3(i, 2, n - 1)
    {
        // 去掉 ak abs(a[k+1]-a[k],a[k]-a[k-1])换为abs(a[k+1]-a[k-1])
        ans = min(ans, asum - abs(a[i + 1] - a[i]) - abs(a[i] - a[i - 1]) + abs(a[i + 1] - a[i - 1]));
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