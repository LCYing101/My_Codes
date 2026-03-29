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
void solve()
{
    char c1, c2;
    scanf("%c~%c", &c1, &c2);
    if (c2 == 'B')
    {
        double n, p;
        scanf("(%lf,%lf)\n", &n, &p);
        printf("E(%c)=%.4lf,D(%c)=%.4lf\n", c1, n * p, c1, n * p * (1 - p));
    }
    else if (c2 == 'P')
    {
        double lamda;
        scanf("(%lf)\n", &lamda);
        printf("E(%c)=%.4lf,D(%c)=%.4lf\n", c1, lamda, c1, lamda);
    }
    else if (c2 == 'G')
    {
        double p;
        scanf("(%lf)\n", &p);
        printf("E(%c)=%.4lf,D(%c)=%.4lf\n", c1, 1 / p, c1, (1 - p) / (p * p));
    }
    else if (c2 == 'U')
    {
        double a, b;
        scanf("(%lf,%lf)\n", &a, &b);
        printf("E(%c)=%.4lf,D(%c)=%.4lf\n", c1, (a + b) / 2, c1, ((b - a) * (b - a)) / 12);
    }
    else if (c2 == 'N')
    {
        double u, o2;
        scanf("(%lf,%lf)\n", &u, &o2);
        printf("E(%c)=%.4lf,D(%c)=%.4lf\n", c1, u, c1, o2);
    }
}
int main()
{
    int tt = read();
    while (tt--)
    {
        solve();
    }
    return 0;
}