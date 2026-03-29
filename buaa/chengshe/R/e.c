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
int main()
{
    ll a = read(), b = read(), c = read(), m = read();
    ll x0 = 0, y0 = 0, z0 = 0;
    ll op, k;
    F(m)
    {
        op = read(), k = read();
        if (op == 1)
        {
            if (k <= x0)
                printf("0\n");
            else
            {
                printf("%lld\n", (k - x0) * (b - y0) * (c - z0));
                x0 = k;
                // y0 = b, z0 = c;
            }
        }
        else if (op == 2)
        {
            if (k <= y0)
                printf("0\n");
            else
            {
                printf("%lld\n", (a - x0) * (k - y0) * (c - z0));
                y0 = k;
                // x0 = a, z0 = c;
            }
        }
        else if (op == 3)
        {
            if (k <= z0)
                printf("0\n");
            else
            {
                printf("%lld\n", (a - x0) * (b - y0) * (k - z0));
                z0 = k;
                // x0 = a, y0 = b;
            }
        }
    }
    return 0;
}