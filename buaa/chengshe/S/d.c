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
char ch[500];
int main()
{
    while(scanf("%s",ch)!=EOF){
        bool l=0,r=0;
        int len = strlen(ch);
        // printf("len=%d\n",len);
        bool flag=0;
        if((ch[0]!='<'&&ch[0]!='=')||(ch[len-1]!='>'&&ch[len-1]!='='))
        flag=1;
        for(int i=1;i<len-1;i++){
            if(ch[i]!='=') flag=1;
        }
        if(flag){
            printf("Not an Arrow\n");
            continue;
        }

        if(ch[0]=='<') l=1;
        if(ch[len-1]=='>') r=1;
        if(l&&r){
            printf("Bidirectional Arrow\n");
        }
        else if(l){
            printf("Left Arrow\n");
        }
        else if(r){
            printf("Right Arrow\n");
        }
        else printf("Not an Arrow\n");
    }
    return 0;
}