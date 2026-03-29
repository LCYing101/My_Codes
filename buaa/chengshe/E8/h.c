#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define max(a, b) a > b ? a : b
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
    ll l, r;
} P;
P points[300005];
ll L, n, to[300005], pre[300005];
int cmp(const void *a, const void *b)
{
    P *pa = (P *)a;
    P *pb = (P *)b;
    if (pa->l > pb->l)
        return 1;
    if (pa->l < pb->l)
        return -1;
    if (pa->r > pb->r)
        return 1;
    return -1;
}
int main()
{
    L = read(), n = read();
    if (n == 0)
    {
        printf("N0\n%lld\n", L);
        return 0;
    }
    ll l, r;
    F3(i, 0, n - 1)
    {
        points[i].l = read(), points[i].r = read();
    }
    qsort(points, n, sizeof(P), cmp);
    // F3(i, 0, n - 1)
    // {
    //     printf("p[%d].l = %lld .r=%lld\n", i, points[i].l, points[i].r);
    // }
    ll cnt = 0; // 0开始
    to[0] = points[0].l, pre[0] = points[0].r;
    F3(i, 1, n - 1)
    {
        if (to[cnt] != points[i].l)
            to[++cnt] = points[i].l;
        pre[cnt] = max(pre[cnt], points[i].r);
    }
    F3(i, 1, cnt)
    pre[i] = max(pre[i - 1], pre[i]);
    // F3(i, 0, cnt)
    // {
    //     printf("to[%d]=%lld pre[%d]=%lld\n", i, to[i], i, pre[i]);
    // }
    // 起点离散化到to 0 ~ cnt
    // pre记录从离散i开始能达到的最右地方
    ll crt = pre[0], len = to[0], num = 1;
    F3(i, 1, cnt)
    {
        if (to[i] <= crt && (to[i + 1] > crt || i == cnt) && pre[i] > crt)
        {
            crt = pre[i];
            num++;
        }
        else if (to[i] > crt)
        {
            len += to[i] - crt;
            crt = pre[i];
        }
    }
    len += L - crt;
    if (!len)
        printf("YE5\n%lld\n", num);
    else
        printf("N0\n%lld\n", len);
    return 0;
}