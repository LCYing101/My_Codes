#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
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
char num[45];
bool flag[50];
ll n;
void dfs(int s)
{
    if (s == 0)
    {
        for (int i = n; i >= 1; i--)
            putchar(num[i]);
        putchar('\n');
        return;
    }
    if (!flag[s])
    {
        num[s] = '0', dfs(s - 1);
        num[s] = '1', dfs(s - 1);
        flag[s] = 1;
    }
    else
    {
        flag[s] = 0;
        num[s] = '1', dfs(s - 1);
        num[s] = '0', dfs(s - 1);
    }
}
int main()
{
    n = read();
    dfs(n);
    return 0;
}