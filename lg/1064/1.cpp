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

const int maxn = 4e4 + 5;
int n, m, v[maxn], p[maxn], q[maxn], val[maxn], dp[maxn];
/* 定义全局变量 */
void solve()
{
    cin >> n >> m;
    vector<vector<int>> a(n + 1);
    F(m)
    {
        cin >> v[i] >> p[i] >> q[i];
        val[i] = v[i] * p[i];
        a[q[i]].emplace_back(i);
    }
    // v价格 p重要度 q主件
    // 01背包 不妨把带0 1 2个副件的情况视为不同物品
    // 问题：枚举时有冲突 对一个主件，有不买 和 买几个附件的情况
    // dp时 把不同情况变成一个dp方程 取最优！
    for (auto i : a[0])
    {
        // 枚举主件
        // F3(j,v[i],n)
        rof(j, n, v[i])
        {
            if (a[i].empty())
                dp[j] = max(dp[j], dp[j - v[i]] + val[i]);
            else if (a[i].size() == 1)
            {
                int &ii = a[i][0];
                dp[j] = max(dp[j], dp[j - v[i]] + val[i]);
                if (j - v[i] - v[ii] >= 0)
                    dp[j] = max(dp[j], dp[j - v[i] - v[ii]] + val[i] + val[ii]);
            }
            else
            {
                int &ii = a[i][0], &iii = a[i][1];
                dp[j] = max(dp[j], dp[j - v[i]] + val[i]);
                if (j - v[i] - v[ii] >= 0)
                    dp[j] = max(dp[j], dp[j - v[i] - v[ii]] + val[i] + val[ii]);
                if (j - v[i] - v[iii] >= 0)
                    dp[j] = max(dp[j], dp[j - v[i] - v[iii]] + val[i] + val[iii]);
                if (j >= v[i] + v[ii] + v[iii])
                    dp[j] = max(dp[j], dp[j - v[i] - v[ii] - v[iii]] + val[i] + val[ii] + val[iii]);
            }
        }
    }
    cout << dp[n] << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}