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
int ans[105];
int pre[4][105];
void solve()
{
    F(100)
    ans[i] = 0,
    pre[1][i] = pre[2][i] = 0;
    int k, n, q;
    cin >> n >> k >> q;
    // min MEX重合区域为k+1 min自己区域内重不重合都为k
    // MEX自己区域就0~k-1 轮流走 保证能搞完
    int c, l, r;
    F(q)
    {
        cin >> c >> l >> r;
        pre[c][l]++, pre[c][r + 1]--;
    }
    int sta1 = 0, sta2 = 0, cnt = 0;
    F(n)
    {
        sta1 += pre[1][i], sta2 += pre[2][i];
        if (sta1 && sta2)
            ans[i] = k + 1;
        else if (sta1)
            ans[i] = k;
        else if (sta2)
            ans[i] = (cnt++) % k;
    }
    F(n) cout << ans[i] << ' ';
    cout << endl;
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