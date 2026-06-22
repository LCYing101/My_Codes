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
char his[50][50];
int his_cnt = 0;
bool is_true(char ch)
{
    if (isdigit(ch) || isalpha(ch) || ch == '_')
        return 1;
    return 0;
}
int cmp(const void *a, const void *b)
{
    return strcmp((char *)a, (char *)b);
}
void solve()
{
    char s[500];
    fgets(s, 205, stdin);
    int len = strlen(s);

    char tmp[50];
    int cnt = 0;

    F3(i, 0, len - 1)
    {
        if (is_true(s[i]))
        {
            tmp[cnt++] = s[i];
        }
        else
        {
            if (!cnt)
                continue;
            tmp[cnt] = '\0', cnt = 0;
            if (isdigit(tmp[0]))
            {
                continue;
            }
            bool find = 0;
            F3(i, 1, his_cnt)
            {
                if (!strcmp(his[i], tmp))
                {
                    find = 1;
                    break;
                }
            }
            if (!find)
                strcpy(his[++his_cnt], tmp);
        }
    }
    qsort(his + 1, his_cnt, sizeof(his[0]), cmp);
    F3(i, 1, his_cnt)
    {
        printf("%s ", his[i]);
    }
    endl;
}
int main()
{
    solve();
    return 0;
}