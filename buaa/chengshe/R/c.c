#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
ll a[100005];
ll m, n;
ll tmp;
int main()
{
    m = read(), n = read();
    if (m == 1)
    {
        tmp = read();
        write(tmp), putchar('\n');
        F(n - 1)
        tmp = read();
        return 0;
    }

    F(n)
    {
        tmp = read();
        ll ss = tmp % m;
        int flag = 0;
        while (a[ss] != 0)
        {
            ss = (ss + 1) % m;
            if (ss == tmp % m)
            {
                flag = 1;
                break;
            }
        }
        if(flag) break;
        a[ss] = tmp;
    }
    F3(i, 0, m - 1)
    write(a[i]), putchar(' ');
    putchar('\n');
    return 0;
}