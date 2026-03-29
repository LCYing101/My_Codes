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
ll _mod;
ull _pow(ll a, ll n)
{
    ull base = a;
    ull ret = 1;
    for (; n; n = n >> 1)
    {
        if (n & 1)                   // 取最低位
            ret = ret * base; // 是1就乘
        base = base * base;   // base增增
    }
    return ret;
}
void solve(){
    ll n,q;
    n = read(),q=read(),_mod=read();
    if(q==0){
        printf("1\n");
        return;
    }
    if(q==1){
        printf("%lld\n",n+1);
        return ;
    }
    ll ans = ((_pow(q,n+1)-1)/(q-1))%_mod;
    printf("%lld\n",(ans+_mod)%_mod);
}
int main()
{
    int tt=read();
    while(tt--){
        solve();
    }
    return 0;
}