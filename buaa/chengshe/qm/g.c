#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-13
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
#define maxn 300005
typedef struct
{
    ll x, y;
    double xx;
    long double k;
    ll dis2;
} P;
P p[maxn];
int cmp(const void *a, const void *b)
{ // pa先
    P *pa = (P *)a, *pb = (P *)b;
    if (fabs(pa->xx - pb->xx) > eps) // 象限不同
        return pa->xx < pb->xx ? 1 : -1;
    // 没有斜率
    if (pa->x == 0 && pb->x == 0)
        return abs(pa->y) < abs(pb->y) ? 1 : -1;
    if (pa->y == 0 && pb->y == 0)
        return abs(pa->x) < abs(pb->x) ? 1 : -1;

    if (fabs(pa->k - pb->k) < eps) // 直线相同
        return pa->dis2 < pb->dis2 ? 1 : -1;
    else
        return pa->k < pb->k ? 1 : -1;
    return 0;
}
int main()
{
    int n = read();
    F3(i, 0, n - 1)
    {
        p[i].x = read(), p[i].y = read();
        ll x = p[i].x, y = p[i].y;
        if (x > 0 && y > 0)
            p[i].xx = 1;
        else if (x < 0 && y > 0)
            p[i].xx = 2;
        else if (x < 0 && y < 0)
            p[i].xx = 3;
        else if (x > 0 && y < 0)
            p[i].xx = 4;
        else
        {
            if (y == 0 && x > 0)
                p[i].xx = 0.5;
            else if (x == 0 && y > 0)
                p[i].xx = 1.5;
            else if (y == 0)
                p[i].xx = 2.5;
            else if (x == 0)
                p[i].xx = 3.5;
        }
        if (x != 0)
            p[i].k = (long double)y / (long double)x;
        p[i].dis2 = x * x + y * y;
    }
    qsort(p, n, sizeof(P), cmp);
    rof(i, n - 1, 0)
    {
        printf("(%lld, %lld)\n", p[i].x, p[i].y);
    }
    return 0;
}