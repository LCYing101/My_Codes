#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned ll;
using P = pair<ll, ll>;
#define int ll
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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n, k, p, m;
    cin >> n >> k >> p >> m;

    vector<int> a(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
    }
    ll C = a[p - 1];

    // 1. 计算第一次打出前需要垫牌的最小花费
    ll cost1 = 0;
    if (p > k)
    {
        vector<ll> front;
        // 只从目标卡牌初始前面的 p-1 张牌中选
        for (int i = 0; i < p - 1; ++i)
        {
            front.push_back(a[i]);
        }
        sort(front.begin(), front.end());
        // 挑出最便宜的 p-k 张打出
        for (int i = 0; i < p - k; ++i)
        {
            cost1 += front[i];
        }
    }
    ll cost2 = 0;
    if (n > k)
    {
        vector<ll> other;
        for (int i = 0; i < n; ++i)
        {
            if (i != p - 1)
            {
                other.push_back(a[i]);
            }
        }
        sort(other.begin(), other.end());
        for (int i = 0; i < n - k; ++i)
        {
            cost2 += other[i];
        }
    }

    if (m < cost1 + C)
    {
        cout << 0 << "\n";
    }
    else
    {
        ll rem = m - (cost1 + C);
        ll ans = 1 + rem / (cost2 + C);
        cout << ans << "\n";
    }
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