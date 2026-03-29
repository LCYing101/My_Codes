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
int n, m, cnt, h[1005][1005];
bool flag[1005][1005];
int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
void dfs(int x, int y)
{
    if (flag[x][y])
        return;
    cnt++;
    flag[x][y] = 1;
    F3(i, 0, 3)
    {
        int cx = x + dx[i], cy = y + dy[i];
        if (cx >= 1 && cx <= n && cy >= 1 && cy <= m && h[cx][cy] > h[x][y])
        {
            dfs(cx, cy);
        }
    }
}
int main()
{
    n = read(), m = read();
    F3(i, 1, n)
    F3(j, 1, m)
    h[i][j] = read();
    int x = read(), y = read();
    dfs(x, y);
    printf("%d\n", cnt);
    return 0;
}