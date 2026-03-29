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

const int maxn = 3e5 + 5;
int a, b[maxn], pre[maxn], dp[maxn];
/* 定义全局变量 */
void solve()
{
    int n, m;
    cin >> n >> m;
    F(n) cin >> a, pre[i] = pre[i - 1] + a;
    F(m) cin >> b[i];
    F3(i, 1, n)
    dp[i] = INF;//删除前i项的最小代价 opt1:不变 opt2:从dp[_i]更新
    F3(j, 1, m) //注意枚举顺序 j按顺序操作的 应该在最外层
    //一般物品是外层 空间是内层
    {
        int _i = 0;
        F3(i, 1, n)
        {
            while (_i + 1 < i && pre[i] > pre[_i] + b[j])
                _i++;
            if (pre[i] > pre[_i] + b[j] || dp[_i] == INF)//没有满足条件的_i
                continue;
            dp[i] = min(dp[i], dp[_i] + m - j);
        }
    }
    cout << (dp[n] == INF ? -1 : dp[n]) << endl;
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