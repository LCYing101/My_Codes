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
    // a不动 b c动
    F3(i, 0, n - 1)
    {
        F3(j, 0, n - 1)
        {
            //
            bool flag = 1;
            F3(k, 1, n)
            {
                if (a[k] < b[(k + i - 1) % n + 1] && b[(k + i - 1) % n + 1] < c[(k + j - 1) % n + 1])
                    continue;
                flag = 0;
                break;
            }
            if (flag)
                cnt++;
        }
    }
    cout << cnt * n << '\n';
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