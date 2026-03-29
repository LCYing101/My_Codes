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
#define maxn 200010
typedef struct
{
    ll b0, v;
    ll sum_day;
} stu;
typedef struct
{
    stu h[maxn]; // b0代表总电量 sum_day代表在多少天没电
    ll size;
} Pqueue;

stu s[maxn];
Pqueue pq;
ll n, k;
//

void swap_stu(stu *a, stu *b) //
{
    stu temp = *a;
    *a = *b;
    *b = temp;
}
void up(Pqueue *pq, int k)
{
    while (k > 1)
    {
        int fa = k / 2;
        if (pq->h[k].sum_day < pq->h[fa].sum_day) //
        {
            swap_stu(&pq->h[k], &pq->h[fa]); //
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
        if (t + 1 <= pq->size && pq->h[t + 1].sum_day < pq->h[t].sum_day)
            t++; // 左子变成右子
        if (pq->h[t].sum_day >= pq->h[k].sum_day)
            break; // 无需下滤了
        swap_stu(&pq->h[k], &pq->h[t]);
        k = t;
    }
}
void push(Pqueue *pq, stu temp) // 进函数再计算
{
    pq->h[++pq->size] = temp; //
    ll b0 = pq->h[pq->size].b0, v = pq->h[pq->size].v;
    pq->h[pq->size].sum_day = b0 / v + 1;
    up(pq, pq->size);
}
stu get_top(Pqueue *pq) // pop + get_top
{
    stu _max = pq->h[1];
    pq->h[1] = pq->h[pq->size--];
    down(pq, 1);
    return _max;
}

//
void init()
{
    F(n)
    s[i].b0 = read();
    F(n)
    s[i].v = read();
}
bool check(ll m)
{
    pq.size = 0;
    F(n)
    push(&pq, s[i]);
    // 建堆
    F3(i, 1, k)
    {
        // b0 v sum_day
        stu top = get_top(&pq);
        if (top.sum_day < i)
            return false;
        else
        {
            top.b0 += m;
            push(&pq, top);
        }
    }
    return true;
}
void bs_search()
{
    ll l = 1, r = 3000000000000, mid;
    while (l <= r)
    {
        mid = mid(l, r);
        // 不能 -》能
        if (!check(mid))
            l = mid + 1;
        else
            r = mid - 1;
    }
    if (l == 3000000000001)
        write(-1), putchar('\n');
    else
        write(l), putchar('\n');
}
int main()
{
    while (scanf("%lld %lld", &n, &k) != EOF)
    {
        init();
        bs_search();
    }
    return 0;
}