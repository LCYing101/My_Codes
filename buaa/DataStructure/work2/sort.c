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
    char *name;
    ll telenum, cnt;
} stu;
stu s[200];
int crt;
char tmp[50];
ll tt;
int cmp(const void *a, const void *b)
{
    return strcmp(((stu *)a)->name, ((stu *)b)->name);
}
void solve()
{
    int n = qread();
    F3(i, 1, n)
    {
        scanf("%s %lld", tmp, &tt);
        int status = 0,cnt = 0;
        F3(j, 1, crt)
        {
            if (!strncmp(s[j].name, tmp, strlen(tmp)) && tt == s[j].telenum)
            {
                status = -1;
                break;
            }
        }
        if (status == -1)
            continue;
        F3(j, 1, crt)
        {
            if (!strncmp(s[j].name, tmp, strlen(tmp)))
            {
                {
                    status = 1;
                    cnt = ++s[j].cnt;
                    break;
                }
            }
        }

        int len = strlen(tmp);
        if (status)
            tmp[len++] = '_', tmp[len++] = cnt + '0', tmp[len] = '\0';
        s[++crt].name = (char *)malloc(strlen(tmp) + 5);
        strcpy(s[crt].name, tmp);
        s[crt].telenum = tt, s[crt].cnt = 0;
    }

    qsort(s + 1, crt, sizeof(stu), cmp);
    F3(i, 1, crt)
    printf("%s %lld\n", s[i].name, s[i].telenum);
}
int main()
{
    solve();
    return 0;
}