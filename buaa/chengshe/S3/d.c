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
bool is_prime[10005];
int main()
{
    int m = read(),n = read();
    is_prime[1]=0;
    F3(i,2,10000){
        bool flag = 0;
        F3(j,2,sqrt(i)) if(i%j == 0) flag=1;
        if(!flag) is_prime[i]=1;
    }
    // F3(i,1,50) printf("is_prime[%d]=%d\n",i,is_prime[i]);
    F3(i,m,n){
        int tmp = i;
        bool flag = 0;
        while(tmp>0){
            if(is_prime[tmp]==0) flag=1;
            tmp/=10;
        }
        if(!flag) printf("%d\n",i);
    }
    return 0;
}