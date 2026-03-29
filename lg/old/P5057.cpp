#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 100005;
int n, m;

void init()
{
    cin >> n >> m;
}
struct sgt_range
{
    bool tr[maxn * 4 + 5]; //tree
    int ls(int a) { return a << 1; }
    int rs(int a) { return (a << 1) | 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushdown(int a)
    {
        if (tr[a])
        {
            tr[ls(a)] = !tr[ls(a)];
            tr[rs(a)] = !tr[rs(a)];
            tr[a] = 0;
        }
    }
    void update(int L, int R, int l, int r, int v)
    {
        if (L <= l && r <= R)
        {
            tr[v] = !tr[v];
            return;
        }
        pushdown(v);
        int m = mid(l, r);
        if (L <= m)
            update(L, R, l, m, ls(v));
        if (m + 1 <= R)
            update(L, R, m + 1, r, rs(v));
    }
    bool seek(int a, int l, int r, int p)// postion 
    {
        if (l == r)
            return tr[p];
        pushdown(p);
        int m = mid(l, r);
        if (a <= m)
            return seek(a, l, m, ls(p));
        else
            return seek(a, m + 1, r, rs(p));
    }
} sgt;
int main()
{
    init();
    int t, l, r;
    while (m--)
    {
        cin >> t;
        if (t == 1)
        {
            cin >> l >> r;
            sgt.update(l, r, 1, n, 1);
        }
        else
        {
            cin >> l;
            cout << sgt.seek(l, 1, n, 1) << endl;
        }
    }
    return 0;
}