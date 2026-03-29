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
char _m[1010],pattern[30];
int main()
{
    while(scanf("%s\n%s",_m,pattern)!=EOF){
        // printf("m=%s p=%s len= %d %d\n",_m,pattern,strlen(_m),strlen(pattern));
        ll len1 = strlen(_m),len2 = strlen(pattern),cnt = 0;
        for(int i=0;i<=len1-len2;i++){
            bool flag = 1;
            for(int j = 0;j<len2;j++){
                if(_m[i+j] != pattern[j]) {flag = 0;break;}
            }
            if(flag) cnt++;
        }
        write(cnt),putchar('\n');
    }
    return 0;
}