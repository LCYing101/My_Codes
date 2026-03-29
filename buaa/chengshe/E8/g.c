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
ll n,d,p;
ll f(ll a){
    if(a%2) return (n+1)*p/2+d*d-d;
    else return n*p/2+d;
}
long long g(long long *a){
    return n*(n+1)*d*d/2 + n*(n-3)*d/2 + d ;
    // if((*a)==0)return d;
    // long long b=(*a)--;
    // long long c=g(a);
    // // printf("d=%lld n=%lld d^n=%lld\n",d,n,d^n);
    // printf("g(%lld)=%lld\n",b,b*(d+d*d)+c-2*d);
    // return b*(d+d*d)-2*d+c;
}
int main()
{
    while(scanf("%lld %lld",&n,&d)!=EOF){
        p = d ^ n;
        // printf("p=%lld\n",p);
        write(f(n)),putchar(' ');
        write(g(&n)),putchar('\n');
    }
    return 0;
}