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
int month[]={0,31,28,31,30,31,30,31,31,30,31,30,31,30};
bool run(int year){
    return (year%4==0 && year%100!=0)||(year%400==0);
}
int main()
{
    int rq;
    while(scanf("%d",&rq)!=EOF){
        int d=(rq%100)+99,m=(rq/100)%100,y=(rq/10000);
        int cnt = 99;
        int flag_run = 0;
        if(run(y)) month[2] = 29,flag_run = 1;
        else month[2] = 28;
        while(cnt > 0){
            if(d <= month[m]) break;
            d -= month[m],m++;
            if(m > 12 && !flag_run){
                m=1,y++;
            }
            else if(m > 13 && flag_run){
                m=1,y++;
            }
            if(run(y)) month[2]=29,flag_run = 1;
            else month[2]=28,flag_run = 0;
        }
        printf("%d\n",d+m*100+y*10000);
    }
    return 0;
}