#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 10000000;
int n, m, a, b;
bool order;
struct _bit
{
    int tr[maxn + 5];
    int lowbit(int a) { return a & -a; }
    int left(int a) { return a - lowbit(a); }
    int fa(int a) { return a + lowbit(a); }
    void update(int p, int add)
    {
        for (; p <= n; p = fa(p))
            tr[p] += add; ///
    }
    void update_range(int l, int r, int add)
    {
        update(l, add);
        update(r + 1, -add);
    }
    int query(int p)
    {
        int ret = 0;//这里并不是全局变量
        for (; p > 0; p = left(p))
            ret += tr[p];
        return ret;
    }

} bit;

int main()
{
    cin >> n >> m;
    while (m--)
    {
        cin >> order;
        if (order)
        {
            cin >> a;
            cout << bit.query(a) << endl;
        }
        else
        {
            cin >> a >> b;
            bit.update_range(a, b, 1);
        }
    }
    return 0;
}