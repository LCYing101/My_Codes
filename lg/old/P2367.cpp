#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 5000000;
int n, p, x, y, z;
struct BIT
{
    int tr[maxn + 5];
    int lb(int p) { return p & -p; }
    int left(int p) { return p - lb(p); }
    int fa(int p) { return p + lb(p); }
    void update(int p, int add)
    {
        for (; p <= n; p = fa(p))
            tr[p] += add;
    }
    void upd_range(int l, int r, int add)
    {
        update(l, add);
        update(r + 1, -add);
    }
    int query(int p)
    {
        int ret = 0;
        for (; p > 0; p = left(p))
            ret += tr[p];
        return ret;
    }
} bit;
void init()
{
    int temp,pre = 0;
    cin >> n >> p;
    F(i, 1, n)
    {
        cin >> temp;
        bit.update(i,temp-pre);
        pre =temp;
    }
}

int main()
{
    init();
    while (p--)
    {
        cin >> x >> y >> z;
        bit.upd_range(x, y, z);
    }

    int _min = 999999999;
    F(i, 1, n)
        _min = min(_min, bit.query(i));
    cout << _min << endl;
    return 0;
}