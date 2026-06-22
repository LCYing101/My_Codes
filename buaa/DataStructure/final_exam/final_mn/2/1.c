#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
#define midl putchar(' ')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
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
// 定义全局变量

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
typedef struct Thing
{
    char kind;
    int time;
    char title[505];
    int id;
} Thing;
Thing thing[505];
int thing_cnt = 0;
int cmp(const void *a, const void *b)
{
    Thing *aa = (Thing *)a, *bb = (Thing *)b;
    if (aa->kind != bb->kind)
        return aa->kind < bb->kind ? -1 : 1;
    if (aa->time != bb->time)
        return aa->time > bb->time ? -1 : 1;
    return aa->id > bb->id ? -1 : 1;
}
void solve()
{
    char tmp;
    int num;
    while (scanf("%c", &tmp) != EOF)
    {
        if (tmp == '\r' || tmp == '\n')
            continue;
        if (tmp == 'E')
        {
            if (!thing_cnt)
                return;
            qsort(thing + 1, thing_cnt, sizeof(Thing), cmp);
            F3(i, 1, thing_cnt)
            printf("%c %d %s\n", thing[i].kind, thing[i].time, thing[i].title);
            return;
        }
        if (tmp == 'A' || tmp == 'B' || tmp == 'C')
        {
            thing[++thing_cnt].kind = tmp, thing[thing_cnt].id = thing_cnt;
            scanf("%d %s", &thing[thing_cnt].time, thing[thing_cnt].title);
        }
        else if (tmp == 'R')
        {
            if (!thing_cnt)
                continue;
            num = qread();
            qsort(thing + 1, thing_cnt, sizeof(Thing), cmp);
            F3(i, 1, num)
            printf("%c %d %s\n", thing[i].kind, thing[i].time, thing[i].title);
            F3(i, num + 1, thing_cnt)
            thing[i - num] = thing[i];
            thing_cnt -= num;
        }
    }
}
int main()
{
    solve();
    return 0;
}