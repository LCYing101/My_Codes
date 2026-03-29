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
char ch[100];
int xs[]={7,9,10,5,8,4,2,1,6,3,7,9,10,5,8,4,2};
char h[]={'1','0','X','9','8','7','6','5','4','3','2'};
int main()
{
    ll n =read();
    scanf("\n");
    while(n--){
        ll ret = 0;
        gets(ch);
        // printf("s=%s\n",ch);
        F3(i,0,16){
            ret+=(ch[i]-'0')*xs[i];
        }
        if(h[ret%11] == ch[17]) printf("YES\n");
        else printf("NO\n");
    }
    return 0;
}