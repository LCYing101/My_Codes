#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 100001;
typedef long long ll;
int n, m, mod, op;
struct sgtpoint
{
    ll tr[4 * maxn + 5], fx[4 * maxn + 5], fa[4 * maxn + 5];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) | 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    sgtpoint()
    {
        F(i, 1, 4 * maxn)
        fx[i] = 1;
    }

    void pushup(int a)
    {
        tr[a] = tr[ls(a)] + tr[rs(a)];
        tr[a]%=mod;
    }

    void build(int l, int r, int p)
    {
        if (l == r)
        {
            cin >> tr[p];
            tr[p] %= mod;
            return;
        }

        int m = mid(l, r);
        build(l, m, ls(p));
        build(m + 1, r, rs(p));
        pushup(p);
    }

    void pdx_(int p, int x) // 用父节点的乘法标记更新自己的数值和标记
    {
        fa[p] *= x;
        fa[p]%=mod;
        fx[p] *= x;
        fx[p]%=mod;
        tr[p] *= x;
        tr[p] %= mod;
    }
    void pushdown(int p, int len) // 下压标记,先乘后加
    {
        if (fx[p] != 1)
        {
            pdx_(ls(p), fx[p]);
            pdx_(rs(p), fx[p]);
            fx[p] = 1;
        }
        if (fa[p] != 0)
        {
            fa[ls(p)] += fa[p];
            fa[ls(p)]%=mod;
            tr[ls(p)] += (len - (len >> 1)) * fa[p];
            tr[ls(p)] %= mod;

            fa[rs(p)] += fa[p];
            fa[rs(p)]%=mod;
            tr[rs(p)] += (len >> 1) * fa[p];
            tr[rs(p)] %= mod;
            fa[p] = 0;
        }
    }
    void update(int L, int R, ll v, int l, int r, int p)
    {
        if (L <= l && r <= R) // 被待更新的区间包含
        {
            if (op == 1)
            {
                pdx_(p, v);
            }
            else
            {
                fa[p] += v;
                fa[p] %= mod;
                tr[p] += (r - l + 1) * v;
                tr[p] %= mod;
            }
            return;
        }
        pushdown(p, r - l + 1); // lazy,先更新孩子再进入
        int m = mid(l, r);
        if (L <= m)
            update(L, R, v, l, m, ls(p));
        if (R >= m + 1)
            update(L, R, v, m + 1, r, rs(p));
        pushup(p);
    }
    int query(int L, int R, int l, int r, int p) // lp
    {
        if (L <= l && r <= R)
            return tr[p] % mod;
        pushdown(p, r - l + 1);
        int m = mid(l, r);
        ll ret = 0;
        if (L <= m)
        {
            ret += query(L, R, l, m, ls(p));
            ret %= mod;
        }
        if (R >= m + 1)
        {
            ret += query(L, R, m + 1, r, rs(p));
            ret %= mod;
        }
        return ret;
    }
} sgt;

int main()
{
    cin >> n >> m >> mod;
    int o, x, y, k;
    sgt.build(1, n, 1);
    F(i, 1, m)
    {
        cin >> o;
        if (o == 1 || o == 2)
        {
            cin >> x >> y >> k;
            op = o;
            sgt.update(x, y, k, 1, n, 1);
        }
        else if (o == 3)
        {
            cin >> x >> y;
            cout << sgt.query(x, y, 1, n, 1) % mod << endl;
        } //
        //         cout<<"次数："<<i<<" ";
        // F(i,1,9){
        //     cout<<sgt.tr[i]<<","<<sgt.fa[i]<< "," << sgt.fx[i] << " ";
        // }
        // cout<<endl;//
    }
    return 0;
}