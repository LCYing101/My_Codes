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
const int maxn = 2e4 + 5;
int a[maxn], b[maxn], c[maxn];
/* 定义全局变量 */
void solve()
{
    int n, cnt = 0;
    cin >> n;
    F(n) cin >> a[i];
    F(n) cin >> b[i];
    F(n) cin >> c[i];
    // a不动 b动
    // b不动 c动
    // 找到cnt1 cnt2
    // ans = n * cnt1 * cnt2
    int cnt1 = 0, cnt2 = 0;
    F3(i, 0, n - 1)
    {
        bool flag = 1;
        F3(k, 1, n)
        {
            int ti = (k + i - 1) % n + 1;
            if (a[k] >= b[ti])
            {
                flag = 0;
                break;
            }
        }
        if (flag)
            cnt1++;
    }
    F3(i, 0, n - 1)
    {
        bool flag = 1;
        F3(k, 1, n)
        {
            int ti = (k + i - 1) % n + 1;
            if (b[k] >= c[ti])
            {
                flag = 0;
                break;
            }
        }
        if (flag)
            cnt2++;
    }
    cout << n * cnt1 * cnt2 << '\n';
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