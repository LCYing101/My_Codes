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
int cnt = 0;
char his_1[100][100], his_2[100][100];
void solve()
{
    char s1[100], s2[100];
    int len = 0;
    char tmp;
    while (scanf("%c", &tmp) != EOF && tmp != '\n')
    {
        if (tmp != '(')
            continue;
        scanf("%[^,], %[^)]", s1, s2);
        if (getchar() == ')')
        {
            bool find = 0;
            F3(i, 1, cnt)
            {
                if (!strcmp(his_1[i], s1) && !strcmp(his_2[i], s2))
                {
                    find = 1;
                    break;
                }
            }
            if (!find)
            {
                cnt++;
                strcpy(his_1[cnt], s1), strcpy(his_2[cnt], s2);
            }
        }
    }
    F3(i, 1, cnt)
    {
        printf("%s %s\n", his_1[i], his_2[i]);
    }
}
int main()
{
    solve();
    return 0;
}