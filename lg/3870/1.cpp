#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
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

const int maxn = 4e5 + 5;

/* 定义全局变量 */
struct Segment_Tree
{
    // 节点存的是区间内开的灯的数量
    int cnt[maxn];
    bool lazy[maxn];
    int ls(int s) { return s << 1; }
    int rs(int s) { return (s << 1) | 1; }
    void build(int l, int r, int s)
    {
        // 灯初始全关闭
        cnt[s] = lazy[s] = 0;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls(s));
        build(mid + 1, r, rs(s));
    }
    void push_up(int s) { cnt[s] = cnt[ls(s)] + cnt[rs(s)]; }
    void push_down(int s, int l, int r)
    {
        if (lazy[s])
        {
            int mid = (l + r) >> 1;
            lazy[ls(s)] ^= 1, lazy[rs(s)] ^= 1;
            cnt[ls(s)] = mid - l + 1 - cnt[ls(s)], cnt[rs(s)] = r - mid - cnt[rs(s)];
            lazy[s] = 0;
        }
    }
    // 区间翻转
    void update(int s, int L, int R, int l, int r)
    {
        if (l <= L && R <= r)
        {
            cnt[s] = R - L + 1 - cnt[s];
            lazy[s] ^= 1;
            return;
        }
        int mid = (L + R) >> 1;
        // L mid  mid+1 R
        push_down(s, L, R);
        if (l <= mid)
            update(ls(s), L, mid, l, r);
        if (r >= mid + 1)
            update(rs(s), mid + 1, R, l, r);
        push_up(s);
    }
    // 区间查询加
    int query(int s, int L, int R, int l, int r)
    {
        if (l <= L && R <= r)
            return cnt[s];
        int mid = (L + R) >> 1;
        push_down(s,L,R);
        int ret = 0;
        if (l <= mid)
            ret += query(ls(s), L, mid, l, r);
        if (r >= mid + 1)
            ret += query(rs(s), mid + 1, R, l, r);
        return ret;
    }
} tr;
void solve()
{
    int n, m;
    cin >> n >> m;
    tr.build(1, n, 1);
    int c, a, b;
    F(m)
    {
        cin >> c >> a >> b;
        if (c == 0)
        {
            // 区间翻转
            tr.update(1, 1, n, a, b);
        }
        else
        {
            // 区间查询
            cout << tr.query(1, 1, n, a, b) << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();
    return 0;
}
