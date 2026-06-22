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
typedef struct LOG
{
    char tel[15];
    char id;
    int in_time, out_time;
} LOG;
LOG raw[1005], ans[1005];
bool flag[1005]; // 该日志已被记录
int cnt = 0;
int cmp(const void *a, const void *b)
{
    LOG *aa = (LOG *)a, *bb = (LOG *)b;
    if (strcmp(aa->tel, bb->tel))
        return strcmp(aa->tel, bb->tel);
    return aa->id < bb->id ? -1 : 1;
}
void solve()
{
    int log_cnt = qread();
    F(log_cnt)
    {
        scanf("%s %c %d %d", raw[i].tel, &raw[i].id, &raw[i].in_time, &raw[i].out_time);
    }
    char des_tel[15];
    scanf("%s", des_tel);
    F3(i, 1, log_cnt)
    {
        if (strcmp(raw[i].tel, des_tel))
            continue;
        int in_time = raw[i].in_time, out_time = raw[i].out_time;
        char id = raw[i].id;
        F3(j, 1, log_cnt)
        {
            if (!strcmp(raw[j].tel, des_tel) || flag[j])
                continue;
            if (raw[j].id == id && max(raw[j].in_time, in_time) <= min(raw[j].out_time, out_time))
            {
                flag[j] = 1;
                F3(k, 1, log_cnt)
                {
                    if(!strcmp(raw[k].tel,raw[j].tel) && raw[k].id == raw[j].id)
                    flag[k] = 1;
                }
                ans[++cnt] = raw[j];
            }
        }
    }
    qsort(ans + 1, cnt, sizeof(LOG), cmp);
    F(cnt)
    {
        printf("%s %c\n", ans[i].tel, ans[i].id);
    }
}
int main()
{
    solve();
    return 0;
}