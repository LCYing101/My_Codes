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
void solve()
{
    char s[10000];
    fgets(s, 9999, stdin);
    int len = strlen(s);
    s[--len] = '\0';
    int i = 0;
    while (i < len)
    {
        int cnt = 1;
        while (s[i + 1] == s[i] + 1)
        {
            cnt++;
            i++;
        }
        if (cnt >= 3)
        {
            // s[i-cnt+1] ~ s[i]
            putchar(s[i] - cnt + 1), putchar('-'), putchar(s[i]);
        }
        else
        {
            i -= cnt - 1;
            putchar(s[i]);
        }
        i++;
    }
}
int main()
{
    solve();
    return 0;
}