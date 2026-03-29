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
int t[1005][1005][2];
int main()
{
    int m = read(), n = read(), sx = read(), sy = read();
    F3(i, 1, n)
    {
        F3(j, 1, m)
        {
            t[i][j][0] = read(), t[i][j][1] = read();
        }
    }
    while(1){
        printf("%d %d\n",sx,sy);
        int tmpx=t[sx][sy][0],tmpy=t[sx][sy][1];
        sx=tmpx,sy=tmpy;
        if(tmpy==0 && tmpx==0) break;
    }
    return 0;
}