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
int status;
void pt()
{
    write(status), putchar('\n');
}
void dfs(int s, int k) // k=0卸下 k=1装上
{
    if (s == 1)
    {
        status ^= 1;
        pt();
        return;
    }
    if (s == 2)
    {
        if (!k)
        {
            status ^= 1 << 1;
            pt();
            status ^= 1;
            pt();
        }
        else
        {
            status ^= 1;
            pt();
            status ^= 1 << 1;
            pt();
        }
        return;
    }
    if (!k)
    {
        dfs(s - 2, 0);          // s-2 ~ 1
        status ^= 1 << (s - 1); // s
        pt();
        dfs(s - 2, 1);
        dfs(s - 1, 0);
    }
    else
    {
        dfs(s - 1, 1);
        dfs(s - 2, 0);
        status ^= 1 << (s - 1); // s
        pt();
        dfs(s - 2, 1);
    }
}
signed main()
{
    int n = read();
    F3(i, 0, n - 1)
    status |= 1 << i;
    dfs(n, 0);
    return 0;
}