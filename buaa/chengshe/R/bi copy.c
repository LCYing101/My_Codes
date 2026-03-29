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
#define maxn 1000005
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
    int l, r, len;
} interval;
typedef struct
{
    interval h[maxn];
    int size;
} Pqueue;

Pqueue pq;
int n, ans[maxn];

bool cmp_inv(interval *a, interval *b) { return a->len != b->len ? a->len < b->len : a->r < b->r; }
void swap_inv(interval *a, interval *b)
{
    interval temp = *a;
    *a = *b;
    *b = temp;
}
void up(Pqueue *pq, int k)
{
    while (k > 1)
    {
        int fa = k / 2;
        if (cmp_inv(&pq->h[k], &pq->h[fa]))
        {
            swap_inv(&pq->h[k], &pq->h[fa]);
            k = fa;
        }
        else
            break;
    }
}
void down(Pqueue *pq, int k)
{
    while (k * 2 <= pq->size)
    {
        int t = k * 2;
        if (t + 1 <= pq->size && cmp_inv(&pq->h[t + 1], &pq->h[t]))
            t++; // 左子变成右子
        if (!cmp_inv(&pq->h[t], &pq->h[k]))
            break; // 无需下滤了
        swap_inv(&pq->h[k], &pq->h[t]);
        k = t;
    }
}
void push(Pqueue *pq, int l, int r)
{
    if (l > r)
        return;
    interval inv;
    inv.l = l, inv.r = r, inv.len = r - l + 1;
    pq->h[++pq->size] = inv;
    up(pq, pq->size);
}
interval get_top(Pqueue *pq)
{
    interval _max = pq->h[1];
    pq->h[1] = pq->h[pq->size--];
    down(pq, 1);
    return _max;
}
int main()
{
    n = read();
    push(&pq, 1, n);
    int cnt = 0;
    while (pq.size)
    {
        interval top = get_top(&pq);
        int l = top.l, r = top.r, mid;
        mid = ((l + r) % 2) ? (l + r + 1) >> 1 : (l + r) >> 1;
        // printf("l=%d r=%d mid=%d\n",l,r,mid);
        ans[mid] = ++cnt;
        push(&pq, l, mid - 1), push(&pq, mid + 1, r);
    }
    F(n) write(ans[i]),putchar(' ');
    putchar('\n');
    return 0;
}