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
void solve()
{
    char s[500];
    fgets(s, 499, stdin);
    int len = strlen(s);
    char tmp[500];
    int cnt = 0;
    int flag = 0; // 1为字母 2为数字
    F3(i, 0, len - 1)
    {
        // 同类字符延续
        if ((flag == 1 && isalpha(s[i])) || (flag == 2 && isdigit(s[i])))
        {
            tmp[cnt++] = s[i];
            continue;
        }
        // 不同类字符：异类或非字母数字
        // 若无需结算
        if (!cnt)
        {
            if (!isdigit(s[i]) && !isalpha(s[i]))
                putchar(s[i]);
            else
            {
                if (isdigit(s[i]))
                    flag = 2, tmp[cnt++] = s[i];
                else
                    flag = 1, tmp[cnt++] = s[i];
            }
            continue;
        }
        // 若需要结算
        tmp[cnt] = '\0';
        rof(i, cnt - 1, 0) putchar(tmp[i]);
        cnt = 0;
        if (!isdigit(s[i]) && !isalpha(s[i]))
            putchar(s[i]);
        else
        {
            if (isdigit(s[i]))
                flag = 2, tmp[cnt++] = s[i];
            else
                flag = 1, tmp[cnt++] = s[i];
        }
    }
    endl;
}
int main()
{
    solve();
    return 0;
}