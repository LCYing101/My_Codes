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
ll x[200005], y[200005];
double dis(ll x1, ll y1, ll x2, ll y2)
{
    return sqrt(((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
}
void solve()
{
    ll n = read();
    double r;
    scanf("%lf", &r);
    F(n)
    x[i] = read(),
    y[i] = read(); // s = 2*pi*r+dis()
    double ans = 2 * acos(-1) * r + dis(x[1], y[1], x[n], y[n]);
    F3(i, 2, n)
    ans += dis(x[i], y[i], x[i - 1], y[i - 1]);
    printf("%.12lf\n", ans);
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