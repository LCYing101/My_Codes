#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int max_range = 500005;
long long n, allsum = 0;
int a[max_range];
int b[max_range];
int c[max_range];
int c_idx;

struct BIT
{
    long long c[max_range];
    int lowbit(int a) { return a & -a; }
    int left_next(int a) { return a - lowbit(a); }
    int fa(int a) { return a + lowbit(a); }

    void update(int pos, int add)
    {
        while (pos <= max_range)
        {
            c[pos] += add;
            pos = fa(pos);
        }
    }

    int pre_query(int a)
    {
        int sum = 0;
        while (a != 0)
        {
            sum += c[a];
            a = left_next(a);
        }
        return sum;
    }

} bit;

void liSan()
{
    sort(a + 1, a + 1 + n);
    for (int i = 1; i <= n; i++)
    {
        if (a[i] != a[i - 1])
        {
            c[++c_idx] = a[i];
        }
    }
}

int li_san_bsearch(int key)
{
    int l = 1;
    int r = c_idx + 1;
    while (l != r)
    {
        int m = (l + r) >> 1;
    }
}

int main()
{
    cin >> n;
    F(i, 1, n)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    liSan();
    F(i, 1, n)
    {
        int t = li_san_bsearch(b[i]);
        // cout << b[i] << " li sna " << t << "\n";
        bit.update(t, 1);
        allsum += i - bit.pre_query(t);
    }
    cout << allsum;
    return 0;
}