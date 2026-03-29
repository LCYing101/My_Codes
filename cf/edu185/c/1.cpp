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
int q[maxn], r[maxn];
/* 定义全局变量 */
void solve()
{
    int n, k;
    cin >> n >> k;
    F(n) cin >> q[i];
    F(n) cin >> r[i];
    // x = q*y + r  ( 0 < r < y )
    sort(q + 1, q + n + 1);
    sort(r + 1, r + n + 1);
    int p1 = 0,cnt = 0;
    while (p1 < n && ((r[p1 + 1] + 1) * q[1] + r[p1 + 1] <= k))
        p1++;
    F3(i, 1, n)
    {
        // x=q[i]*y+r
        // remove q[i],r[p1]
        while(p1>0 && ((r[p1]+1)*q[i]+r[p1] > k)) p1--;
        if (!p1) break;
        else{
            p1--;cnt++;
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