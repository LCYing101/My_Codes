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
typedef struct user
{
    int id;
    char name[30];
    int time;
} user;
user stu[105];
int cmp(const void *a, const void *b)
{
    user *aa = (user *)a, *bb = (user *)b;
    if (aa->time != bb->time)
        return aa->time > bb->time ? -1 : 1;
    return aa->id < bb->id ? -1 : 1;
}
void solve()
{
    int n = qread(), cnt = 0;
    int id, time;
    char name[30];
    F(n)
    {
        scanf("%d %s %d", &id, name, &time);
        bool find = 0;
        F3(j, 1, cnt)
        {
            if (stu[j].id == id && !strcmp(stu[j].name, name))
            {
                stu[j].time += time, find = 1;
                break;
            }
        }
        if (find)
            continue;
        else
            stu[++cnt].id = id, strcpy(stu[cnt].name, name), stu[cnt].time = time;
    }
    qsort(stu + 1, cnt, sizeof(user), cmp);
    F(cnt)
    printf("%d %s %d\n",stu[i].id,stu[i].name,stu[i].time);
}
int main()
{
    solve();
    return 0;
}