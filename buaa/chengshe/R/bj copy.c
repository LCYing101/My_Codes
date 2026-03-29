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
void dfs(int l, int r, int s)
{
    if (l > r)
        return;
    int len = r - l + 1;
    if (len % 2)
    {                                       // odd
        int mid = l + ((len + 1) >> 1) - 1; // l~mid-1 mid mid+1~r
        dfs(l, mid - 1, s + 1);
        printf("%d ", s + 1);
        dfs(mid + 1, r, s + len / 2 + 1);
    }
    else
    { // even
        int mid = len / 2 + l;
        // l~mid-1 mid mid+1~r
        dfs(l, mid - 1, s + r - mid + 1);
        printf("%d ", s + 1);
        dfs(mid + 1, r, s + 1);
    }
}
int main()
{
    int n = read();
    dfs(1, n, 0);
    putchar('\n');
    return 0;
}