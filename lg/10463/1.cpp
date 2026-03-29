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
const int maxn = 5e5 + 5;
int a[maxn], n;
int gcd(int a, int b)
{
    return b == 0 ? a : gcd(b, a % b);
}
struct segtree
{
    int dif[4 * maxn], _gcd[4 * maxn];
    int ls(int p) { return p << 1; } // 左儿子下标，下右
    int rs(int p) { return (p << 1) | 1; }
    void pushup(int s)
    {
        _gcd[s] = gcd(_gcd[ls(s)], _gcd[rs(s)]);
        dif[s] = dif[ls(s)] + dif[rs(s)];
    } // 更新节点s的值
    void build(int l, int r, int s)
    {
        if (l == r)
        {
            _gcd[s] = dif[s] = a[l] - a[l - 1];
            return;
        }
        build(l, mid(l, r), ls(s));
        build(mid(l, r) + 1, r, rs(s));
        pushup(s); // ※
    }
    void upd(int s, int pos, int l, int r, int val)
    {
        if (l == r)
        {
            dif[s] += val, _gcd[s] += val;
            return;
        }
        if (pos <= mid(l, r))
            upd(ls(s), pos, l, mid(l, r), val);
        else
            upd(rs(s), pos, mid(l, r) + 1, r, val);
        pushup(s);
    }
    ll query(int L, int R, int l, int r, int s)
    {
        // pushup(s);
        if (L <= l && r <= R)
            return dif[s];
        ll ret = 0;
        if (L <= mid(l, r)) // 沾到就更新
            ret += query(L, R, l, mid(l, r), ls(s));
        if (R > mid(l, r))
            ret += query(L, R, mid(l, r) + 1, r, rs(s));
        return ret;
    }
    ll g_query(int L, int R, int l, int r, int s)
    {
        // pushup(s);
        if (L <= l && r <= R)
            return _gcd[s];
        int ret = 0;
        if (L <= mid(l, r))
        { // 沾到就更新
            ret = gcd(ret, g_query(L, R, l, mid(l, r), ls(s)));
        }
        if (R > mid(l, r))
        {
            ret = gcd(ret, g_query(L, R, mid(l, r) + 1, r, rs(s)));
        }
        return ret;
    }
    void opc(int l, int r, int val) // pre[l]+val pre[r+1] -val
    {
        upd(1, l, 1, n, val);
        if (r < n)
            upd(1, r + 1, 1, n, -val);
    }
    void opq(int l, int r)
    {
        int tmp = query(1, l, 1, n, 1), tt = g_query(l + 1, r, 1, n, 1);
        cout << abs(gcd(tmp, tt)) << endl;
    }
} tr;
/* 定义全局变量 */
void solve()
{
    int m;
    cin >> n >> m;

    F(n) cin >> a[i];

    tr.build(1, n, 1);

    char ch;
    int l, r, d;
    F(m)
    {
        cin >> ch;
        if (ch == 'C')
        {
            cin >> l >> r >> d;
            tr.opc(l, r, d);
        }
        else
        {
            cin >> l >> r;
            tr.opq(l, r);
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}