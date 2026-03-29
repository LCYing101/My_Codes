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
char ch[200005];
int main()
{
    while(scanf("%s\n",ch)!=-1){
        int ans = 0;
        int len = strlen(ch);
        // if(ch[len-2] == '\n'||ch[len-2] == '\r') len-=2,ch[len-2]='\0';
        // if(ch[len-1] == '\n'||ch[len-1] == '\r') len-=1,ch[len-1]='\0';
        // 0 ~ len-1
        int l=0,r=len-1;
        // printf("len=%d\n",len);
        // printf("%s\n",ch);
        while(l<r){
            if(ch[l]!=ch[r]) ans++;
            l++,r--;
        }
        write(ans);
        putchar('\n');
    }
    return 0;
}