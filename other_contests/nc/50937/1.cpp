#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, ans = 0;
    cin >> n;
    F(n) cin >> a[i];
    sort(a + 1, a + n + 1);
    if (n % 2)
    {
        // 1 ~ n/2 n/2+1 n/2+1 ~ n
        F(n)
        ans += abs(a[n / 2 + 1] - a[i]);
    }
    else
    {
        F(n / 2)
        ans += abs(a[n - i + 1] - a[i]);
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}