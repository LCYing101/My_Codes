#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VP vector<P>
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

const int maxn = 8e5 + 5;

/* 定义全局变量 */
struct star
{
    int x, y, l;
};
struct Event
{
    int x, y1, y2, val; // y1 y2 是下上界
    bool operator<(const Event &other) const
    {
        if (x != other.x)
            return x < other.x;
        return val < other.val; // 重叠时不能先加 否则让开边界变闭区间了
    }
};
struct Segment_Tree
{
    // 维护区间最值和区间加
    // 目的是在event中实时更新并维护最值
    // 注：最值是实时最值 不是静态的
    int lazy_tag[maxn], max_val[maxn];
    int ls(int s) { return s << 1; }
    int rs(int s) { return (s << 1) | 1; }
    void push_up(int s) { max_val[s] = max(max_val[ls(s)], max_val[rs(s)]); }
    // build -> 多测清空
    void build(int l, int r, int s)
    {
        lazy_tag[s] = max_val[s] = 0;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls(s));
        build(mid + 1, r, rs(s));
        push_up(s);
    }
    void push_down(int s)
    {
        if (lazy_tag[s])
        {
            // 不维护与区间长度有关的性质 如和
            lazy_tag[ls(s)] += lazy_tag[s], max_val[ls(s)] += lazy_tag[s];
            lazy_tag[rs(s)] += lazy_tag[s], max_val[rs(s)] += lazy_tag[s];
            lazy_tag[s] = 0;
        }
    }
    void update(int s, int L, int R, int l, int r, int val)
    {
        // 区间加val
        if (l <= L && R <= r)
        {
            max_val[s] += val, lazy_tag[s] += val;
            return;
        }
        push_down(s);
        int mid = (L + R) >> 1;
        // L mid  mid+1 R
        if (l <= mid)
            update(ls(s), L, mid, l, r, val);
        if (r >= mid + 1)
            update(rs(s), mid + 1, R, l, r, val);
        push_up(s);
    }

} tr;

void solve()
{
    int n;
    int w, h; // 窗口的宽和高
    cin >> n >> w >> h;
    vector<Event> events;
    VI yy;
    int x, y, l;
    F(n)
    {
        cin >> x >> y >> l;
        events.push_back({x, y, y + h - 1, l});
        events.push_back({x + w, y, y + h - 1, -l});
        yy.push_back(y);
        yy.push_back(y + h - 1);
    }
    sort(yy.begin(), yy.end());
    yy.erase(unique(yy.begin(), yy.end()), yy.end());
    int m = yy.size();
    // 线段树大小为什么是m A: 通过离散化 + 线段树约束y轴 (x轴通过枚举事件顺序隐式约束
    // 
    tr.build(1, m, 1);

    sort(events.begin(), events.end());
    ll ans = 0;
    for (const auto &e : events)
    {
        int L = lower_bound(yy.begin(), yy.end(), e.y1) - yy.begin() + 1;
        int R = lower_bound(yy.begin(), yy.end(), e.y2) - yy.begin() + 1;
        tr.update(1, 1, m, L, R, e.val);
        ans = max(ans, tr.max_val[1]);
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