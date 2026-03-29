#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;

/* 定义全局变量 */
int dp[maxn], n, a[maxn], pre[maxn];
bool check(int m)
{
    // dp[i] 表示直接阻挡第i个元素时的格挡点之和
    int j = 0;
    dp[1] = a[1];
    deque<int> dq;
    dq.push_back(0),dq.push_back(1);
    F3(i, 2, n + 1)
    {
        // dp[i] = min(dp[k]) + a[i]
        while (pre[i-1] - pre[j] > m && j < i)
            j++;
        if (i == j)
            return false;
        // 在[j,i-1]中找到最小的dp[k]
        while (!dq.empty() && dq.front() < j)
            dq.pop_front();
        if (dq.empty())
            return false;

        dp[i] = dp[dq.front()] + a[i];

        while (!dq.empty() && dp[i] <= dp[dq.back()])
            dq.pop_back();
        dq.push_back(i);
    }
    return dp[n + 1] <= m;
}
void solve()
{
    cin >> n;
    int l = 1, r = 0, mid, ans;
    F(n)
    {
        cin >> a[i];
        r += a[i], pre[i] = pre[i - 1] + a[i];
    }
    a[n + 1] = 0;
    while (l <= r)
    {
        mid = mid(l, r);
        // 左边不行 右边行
        if (!check(mid))
        {
            l = mid + 1;
        }
        else
        {
            ans = mid;
            r = mid - 1;
        }
    }
    cout << ans << endl;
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