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
#define rof(i,s,t) for(int i=s;i>=t;i--)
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
double x[1005],y[1005],xx,yy;
int main()
{
    int n = read();
    F(n) scanf("%lf",&x[i]),xx+=x[i];
    F(n) scanf("%lf",&y[i]),yy+=y[i];
    xx/=n,yy/=n;
    double ans = 0;
    F(n){
        ans+=(x[i]-xx)*(y[i]-yy);
    }
    double di1 = 0,di2 = 0;
    F(n){
        di1+=(x[i]-xx)*(x[i]-xx);
    }
    F(n){
        di2+=(y[i]-yy)*(y[i]-yy);
    }
    di1 = sqrt(di1*di2);
    ans/=di1;
    printf("%.2lf\n",ans);
    return 0;
}