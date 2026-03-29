#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
const int maxn = 1e5 + 5;
ll n, q, m;

/* 定义全局变量 */
struct segmentree
{
    ll tr[4 * maxn], fa[4 * maxn], fx[4 * maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) | 1; }
    void pushup(int s) { tr[s] = (tr[ls(s)] + tr[rs(s)]) % m; }
    segmentree()
    {
        F3(i, 1, 4 * maxn)
        fx[i] = 1;
    }
    void build(int l, int r, int s)
    {
        if (l == r)
        {
            cin >> tr[s];
            tr[s] %= m;
            return;
        }
        build(l, mid(l, r), ls(s));
        build(mid(l, r) + 1, r, rs(s));
        pushup(s);
    }
    void pdx_(int s, int v)
    {
        tr[s] *= v, tr[s] %= m;
        fa[s] *= v, fa[s] %= m;
        fx[s] *= v, fx[s] %= m;
    }
    void pushdown(int s, int len)
    {
        if (fx[s] != 1)
        {
            pdx_(ls(s), fx[s]);
            pdx_(rs(s), fx[s]);
            fx[s] = 1;
        }
        if (fa[s] != 0)
        {
            tr[ls(s)] += fa[s] * (len - (len >> 1)), tr[ls(s)] %= m;
            tr[rs(s)] += fa[s] * (len >> 1), tr[rs(s)] %= m;
            fa[ls(s)] += fa[s], fa[ls(s)] %= m;
            fa[rs(s)] += fa[s], fa[rs(s)] %= m;
            fa[s] = 0;
        }
    }
    void update(int L, int R, ll v, int l, int r, int s, int op)
    {
        if (L <= l && r <= R)
        {
            if (op == 1)
                pdx_(s, v);
            else
            {
                fa[s] += v, fa[s] %= m;
                tr[s] += (r - l + 1) * v, tr[s] %= m;
            }
            return;
        }
        pushdown(s, r - l + 1);
        if (L <= mid(l, r)) // 沾到就更新
            update(L, R, v, l, mid(l, r), ls(s), op);
        if (R >= mid(l, r) + 1)
            update(L, R, v, mid(l, r) + 1, r, rs(s), op);
        pushup(s);
    }
    ll query(int L, int R, int l, int r, int s)
    {
        if (L <= l && r <= R)
            return tr[s] % m;
        pushdown(s, r - l + 1);
        ll ret = 0;
        if (L <= mid(l,r)) // 沾到就更新
            ret += query(L, R, l, mid(l,r), ls(s)), ret %= m;
        if (R >= mid(l,r) + 1)
            ret += query(L, R, mid(l,r) + 1, r, rs(s)), ret %= m;
        return ret;
    }
} sgt;
void solve()
{
    cin >> n >> q >> m;
    sgt.build(1, n, 1);
    int op, x, y, k;
    F(q)
    {
        cin >> op;
        if (op == 1 || op == 2)
        {
            cin >> x >> y >> k;
            sgt.update(x, y, k, 1, n, 1, op);
        }
        else
        {
            cin >> x >> y;
            cout << sgt.query(x, y, 1, n, 1) % m << endl;
        }
        //                 cout<<"次数："<<i<<" ";
        // F3(i,1,9){
        //     cout<<sgt.tr[i]<<","<<sgt.fa[i]<< "," << sgt.fx[i] << " ";
        // }
        // cout<<endl;//
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}