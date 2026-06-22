#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned int;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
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
// [数值,步数]
vector<P> get_reachable(int x)
{
    vector<P> res;
    int d = 0;
    int orig = x;
    while (x > 1)
    {
        res.push_back({x, d});
        if (x % 2 == 0)
            x /= 2;
        else
            x += 1;
        d++;
    }
    res.push_back({1, d});
    // 如果初始就是 1
    if (orig == 1)
    {
        res.push_back({2, 1});
    }
    sort(res.begin(), res.end(), [](const P &a, const P &b)
         { return a.first < b.first; });

    return res;
}

// 二分查找指定数值的最小步数
int find_dist(const vector<P> &R, int val)
{
    int l = 0, r = R.size() - 1;
    while (l <= r)
    {
        int mid = l + (r - l) / 2;
        if (R[mid].first == val)
            return R[mid].second;
        if (R[mid].first < val)
            l = mid + 1;
        else
            r = mid - 1;
    }
    return -1;
}

struct tochose
{
    int val, cost;
    bool valid;
};
void solve()
{
    int n;
    cin >> n;
    VI a(n);
    F3(i, 0, n - 1)
    cin >> a[i];
    sort(a.begin(), a.end());
    vector<tochose> may_chose;
    auto R0 = get_reachable(a[0]);
    for (auto p : R0)
    {
        may_chose.push_back({p.first, p.second, true});
    }

    // 遍历剩余的每一个数字，更新候选目标的总步数
    for (int i = 1; i < n; i++)
    {
        auto R = get_reachable(a[i]);
        for (auto &i : may_chose)
        {
            if (!i.valid)
                continue;
            int d = find_dist(R, i.val);
            if (d != -1)
            {
                i.cost += d; // 如果可达，累加步数
            }
            else
            {
                i.valid = false;
            }
        }
    }

    int ans = INF;
    for (auto i : may_chose)
        if (i.valid)
            ans = min(ans, i.cost);

    cout << ans << "\n";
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