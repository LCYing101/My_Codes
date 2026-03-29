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
int n;
double a[50][50], b[50], x[50], x0[50], e;
void solve()
{
    bool flag = 1;
    while (flag)
    {
        F(n)
        x0[i] = x[i];
        F3(i, 1, n)
        {
            double sum = 0;
            F3(j, 1, n)
            if(j!=i)
            sum += a[i][j] * x0[j];
            x[i] = (-sum + b[i]) / a[i][i];
        }

        double sum = 0;
        F(n)
        sum += fabs(x[i] - x0[i]);
        if (sum < e)
        {
            flag = 0;
            F(n)
            printf("%.3lf ",x[i]);
            putchar('\n');
        }
    }
}
int main()
{
    n = read();
    F3(i, 1, n)
    F3(j, 1, n)
    scanf("%lf",&a[i][j]);
    F(n)
    scanf("%lf",&b[i]);
    F(n)
    scanf("%lf",&x[i]);
    scanf("%lf",&e);
    solve();
    return 0;
}