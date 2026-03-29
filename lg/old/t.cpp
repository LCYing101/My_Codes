#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl

int n, m;

template<int max_range>
struct BIT
{

    int c[max_range];

    int lowbit(int a)
    {
        return a & -a;
    }

    int fa_idx(int a)
    {
        return a + lowbit(a);
    }

    int left_next(int a)
    {
        return a - lowbit(a);
    }

    int pre_sum(int a)
    {
        int sum = 0;
        for (; a != 0; a = left_next(a))
            sum += c[a];
        return sum;
    }

    int query_sum(int a, int b)
    {
        return pre_sum(b) - pre_sum(a - 1);
    }

    void update(int pos, int add)
    {
        for (; pos <= n; pos = fa_idx(pos))
            c[pos] += add;
    }
};

BIT<50005> mybit;
BIT<100> mybit2;
void
init()
{
    cin >> n >> m;
    F(i, 1, n)
    {
        int t;
        cin >> t;
        mybit.update(i, t);
    }
}
int main()
{
    init();
    int a, b, cc;
    F(i, 1, m)
    {
        cin >> a >> b >> cc;
        if (a == 1)
        {
            mybit.update(b, cc);
        }
        if (a == 2)
            cout << mybit.query_sum(b, cc) << endl;
    }
    return 0;
}