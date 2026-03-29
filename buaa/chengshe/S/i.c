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
double x[15], y[15], r[15];
double deal(int i, int j)
{
    double dis = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]));
    if (dis >= r[i] + r[j])
        return 0;
    if (r[i] >= dis + r[j])
        return acos(-1) * r[j] * r[j];
    if (r[j] >= dis + r[i])
        return acos(-1) * r[i] * r[i];
    // j = 1, i = 2
    double sita1, sita2;
    sita1 = 2.0000 * acos((r[j] * r[j] + dis * dis - r[i] * r[i]) / (r[j] * dis * 2.00));
    sita2 = 2.0000 * acos((r[i] * r[i] + dis * dis - r[j] * r[j]) / (r[i] * dis * 2.00));
    double s1 = sita1 * r[j] * r[j] - r[j] * r[j] * sin(sita1),
           s2 = sita2 * r[i] * r[i] - r[i] * r[i] * sin(sita2);
    return (s1 + s2) / 2.000;
}
void solve()
{
    int n = read();
    double ans = 0;
    F(n)
    {
        x[i] = read(), y[i] = read(), r[i] = read();
        ans += acos(-1) * r[i] * r[i];
    }
    F3(i, 1, n)
    {
        F3(j, i + 1, n)
        {
            ans -= deal(i, j);
        }
    }
    printf("%.4lf\n", ans);
}
int main()
{
    int t = read();
    while (t--)
        solve();
    return 0;
}