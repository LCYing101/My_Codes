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
char ch[100100];
int sta[100100],cnt=0;
int main()
{
    ll t = read();
    scanf("\n");
    while(t--){
        cnt=0;
        fgets(ch,100010,stdin);
        ll len = strlen(ch) - 1;
        if(ch[len-1]=='\r') len--;
        sta[++cnt] = ch[0];
        F3(i,1,len-1){
            if(sta[cnt]+32 == ch[i]) cnt--;
            else sta[++cnt] = ch[i];
        }
        if(!cnt) printf("Done!\n");
        else{
            for(int i=1;i<=cnt;i++){
                putchar(sta[i]);
            }
            putchar('\n');
        }
    }
    return 0;
}