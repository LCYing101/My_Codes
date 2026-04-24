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
typedef struct
{
    char s[105];
    int cnt;
} Node;
Node mine[105];
int num = 0;
char forward_stack[105][200], back_stack[105][200];
char history[205][200];
char st[205][200];
char moren[] = "https://www.baidu.com/";
int his_cnt = 0;
int forward_cnt = 0, back_cnt = 0;

char *filter(char s[])
{
    // https://www.baidu.com/  s+8
    char *s2 = s + 8;
    char *find = strchr(s2, '/');
    s2[find - s2] = '\0';
    return s2;
}
void solve()
{
    char order[10];
    char link[100], curr[100];
    strcpy(curr, moren);
    strcpy(history[++his_cnt], curr);
    while (scanf("%s", order) && strcmp(order, "QUIT") != 0)
    {
        if (order[0] == 'V')
        {
            strcpy(back_stack[++back_cnt], curr);
            scanf("%s", link);
            strcpy(curr, link);
            strcpy(history[++his_cnt], curr);
            forward_cnt = 0;
        }
        else if (order[0] == '<')
        {
            if (!back_cnt)
                continue;
            strcpy(forward_stack[++forward_cnt], curr);
            strcpy(curr, back_stack[back_cnt--]), strcpy(history[++his_cnt], curr);
        }
        else
        {
            if (!forward_cnt)
                continue;
            strcpy(back_stack[++back_cnt], curr);
            strcpy(curr, forward_stack[forward_cnt--]), strcpy(history[++his_cnt], curr);
        }
    }
    int opt = qread();
    if (opt)
    {
        F3(i, 1, his_cnt)
        puts(history[i]);
    }
    else
    {
        F3(i, 1, his_cnt)
        {
            puts(history[i]);
            bool flag = 0;
            char *ft = filter(history[i]);
            F3(i, 1, num)
            {
                if (!strcmp(mine[i].s, ft))
                {
                    mine[i].cnt++;
                    flag = 1;
                    break;
                }
            }
            if (!flag)
                mine[++num].cnt = 1, strcpy(mine[num].s, ft);
        }
        int _max = -1, idx = -1;
        F3(i, 1, num)
        {
            if (mine[i].cnt > _max)
                _max = mine[i].cnt, idx = i;
        }
        printf("%s %d\n", mine[idx].s, mine[idx].cnt);
    }
}
int main()
{
    solve();
    return 0;
}