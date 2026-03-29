#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const long long maxn = 100000;
long long n, w, a, b;
char order;

struct BIT
{
    long long tr[maxn + 5];
    int lb(int p) { return p & -p; }
    int left(int p) { return p - lb(p); }
    int fa(int p) { return p + lb(p); }
    void update(int p, int add)
    {
        for (; p <= n; p = fa(p))
            tr[p] += add;
    }
    long long query(int p)
    {
        long long ret = 0;
        for (; p > 0; p = left(p))
            ret += tr[p];
        return ret;
    }
} bit1;
int main()
{
    cin >> n >> w;
    while (w--)
    {
        cin >> order;
        if (order == 'x')//
        {
            cin >> a >> b;
            bit1.update(a, b);
        }
        else
        {
            cin >> a >> b;
            cout << bit1.query(b)-bit1.query(a-1) << endl;
        }
    }
    return 0;
}