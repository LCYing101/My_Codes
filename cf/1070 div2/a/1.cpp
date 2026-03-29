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
int a[105], dy[105];
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a[i];
    vector<int> b;
    int cnt = 0;
    rof(i, n, 1)
    {
        if (b.empty())
            b.emplace_back(a[i]);
        else
        {
            while (a[i] > b.back() && !b.empty())
            {
                cnt++;
                b.pop_back();
            }
            b.emplace_back(a[i]);
        }
    }
    cout << cnt << endl;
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