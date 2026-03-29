#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int read()
{
    int k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
int x[50][50],y[50][50];
int main()
{
    int n,m;
    n = read();
    m = read();
    F3(i,1,n)
    F3(j,1,n)
    x[i][j] =read();
    F3(i,1,m)
    F3(j,1,m)
    y[i][j] = read();
    F3(i,1,m-n+1){
        F3(j,1,m-n+1){ // 左上是(i,j)
            ll ret = 0;
            F3(dx,1,n){
                F3(dy,1,n){
                    ret += x[dx][dy]*y[i+dx-1][j+dy-1];
                }
            }
            printf("%lld ",ret);
        }
        putchar('\n');
    }
    return 0;
}