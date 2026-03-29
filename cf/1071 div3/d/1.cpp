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
void solve()
{
    int n;
    cin >> n;
    cout << (1LL << n) - 1 << ' ';
    // cout << tmp - (1LL << (n - 1)) << ' ';
    F3(i, 1, n)
    {
        int s = 1 << (i - 1);
        F3(j, 0, s-1)
        {
            int tmp = j << (n - i + 1);
            cout << tmp + (1LL<<(n-i))-1 << ' ';
        }
    }
    cout << '\n';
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