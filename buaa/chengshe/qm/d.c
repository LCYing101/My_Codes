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
int a[1010][1010];
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1}, dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
void solve()
{
    int n = read(),px,py;
    F3(i, 1, n)
    F3(j, 1, n)
    {
        a[i][j] = read();
        if(a[i][j]==2) px = i,py = j;
    }
    int cnt = 0;
    F3(i,0,7){
        int cx=px+dx[i],cy=py+dy[i];
        while(cx>=1 && cx<=n && cy>=1 && cy<=n && a[cx][cy]!=1)
        {
            cnt++,cx+=dx[i],cy+=dy[i];
        }
    }
    printf("%d\n",cnt);
}
int main()
{
    int t = read();
    while (t--)
        solve();
    return 0;
}