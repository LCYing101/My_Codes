#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
bool cmp(int a, int b) { return a > b; }
void solve()
{
    int n, a[105];
    cin >> n;
    F(n) cin >> a[i];
    sort(a + 1, a + n + 1, cmp);
    // F(n) cout << a[i] << ' ';
    if (a[1] == 0) // 全是0
    {
        cout << "NO" << '\n';
        return;
    }
    int pos = -1;
    F3(i, 2, n)
    if (a[i] == 0)
    {
        pos = i - 1;
        break;
    }

    if (pos == -1) // 没有0
    {
        cout << "NO" << '\n';
        return;
    }

    // 1~pos 非0  pos+1 ~ n 为0
    if (a[pos] == 1 || pos + 1 == n)
    {
        cout << "YES" << '\n';
        return;
    }
    cout << "NO" << '\n';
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