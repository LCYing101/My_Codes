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
typedef struct stu
{
    int id;
    char name[25];
    int seat;
} stu;
stu t1[105];
int cmp_t1(const void *a, const void *b)
{
    stu *aa = (stu *)a, *bb = (stu *)b;
    if (aa->seat != bb->seat)
        return aa->seat < bb->seat ? -1 : 1;
    return aa->id < bb->id ? -1 : 1;
}
int cmp_t3(const void *a, const void *b)
{
    stu *aa = (stu *)a, *bb = (stu *)b;
    return aa->id < bb->id ? -1 : 1;
}
void solve()
{
    FILE *fin = fopen("in.txt", "r");
    FILE *fout = fopen("out.txt", "w");
    int n = qread();
    int M = -1;
    F(n)
    fscanf(fin, "%d %s %d", &t1[i].id, t1[i].name, &t1[i].seat), M = max(M, t1[i].seat);
    // 调试
    // F(n)
    // fprintf(fout, "%d %s %d\n", t1[i].id, t1[i].name, t1[i].seat);
    // return;
    //
    qsort(t1 + 1, n, sizeof(stu), cmp_t1);
    int q = min(M, n);
    int n_q[105], n_cnt = 0;
    // 统计漏排的座位号
    F3(i, 1, q)
    {
        bool find = 0;
        F3(j, 1, n)
        {
            if (t1[j].seat == i)
            {
                find = 1;
                break;
            }
        }
        if (!find)
            n_q[++n_cnt] = i;
    }
    int r = n;
    F3(i, 1, n_cnt)
    {
        if(t1[r].seat > n_q[i])
        t1[r--].seat = n_q[i];
    }
    qsort(t1 + 1, n, sizeof(stu), cmp_t1);
    int m = t1[n].seat;
    int que[105], cnt = 0;
    F3(i, 2, n)
    {
        if (t1[i].seat == t1[i - 1].seat)
            que[++cnt] = i;
    }
    F3(i, 1, cnt)
    {
        int crt = que[i];
        t1[crt].seat = m + i;
    }
    qsort(t1 + 1, n, sizeof(stu), cmp_t3);
    F3(i, 1, n)
    {
        fprintf(fout, "%d %s %d\n", t1[i].id, t1[i].name, t1[i].seat);
    }
}
int main()
{
    solve();
    return 0;
}