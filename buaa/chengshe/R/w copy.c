#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-16
#define half_pi 1.57079632679489661923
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
typedef struct
{
    double l, r;
} pair;
pair P[100010];
int cnt;
int cmp(const void *a, const void *b)
{
    pair *pa = (pair *)a, *pb = (pair *)b;
    if (pa->l - pb->l > eps)
        return 1;
    if (pa->l - pb->l < -eps)
        return -1;
    return 1;
}
int main()
{

    int n = read();
    double x, y, r;

    F(n)
    {
        scanf("%lf %lf %lf", &x, &y, &r);
        double dis = sqrt(x * x + y * y);
        double b = atan(y / x), a = asin(r / dis);
        cnt++;
        P[cnt].l = b - a, P[cnt].r = b + a;
    }
    qsort(P + 1, n, sizeof(pair), cmp);
    // F(n)
    // printf("P[%d].l=%lf .r=%lf\n", i, P[i].l, P[i].r);

    // 计算不可飞行区间inv
    double left = P[1].l, right = P[1].r;
    double inv = 0.0000000;
    F3(i, 2, n)
    {
        if (P[i].l - right > eps)
            inv += right - left, left = P[i].l, right = P[i].r;
        else if (right - P[i].r < -eps)
            right = P[i].r;
    }
    inv += right - left;

    printf("%.3lf\n", 1.0000000 - inv / half_pi);
    return 0;
}