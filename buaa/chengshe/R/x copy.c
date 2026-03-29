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
ll dif[2000000];
int main()
{
    ll n = read();
    ll l,r,_max=0;
    F(n){
        l = read(),r = read();
        if(r>_max) _max = r;
        dif[l]++,dif[r]--;
    }
    ll sum = 0,ans = 0;
    F3(i,0,1048576){
        // printf("dif[%d]=%lld\n",i,dif[i]);
        sum +=dif[i];
        if(sum) ans++;
    }
    write(ans),putchar('\n');
    return 0;
}