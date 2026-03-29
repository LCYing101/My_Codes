#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
//视频md5生成：md5sum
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
#define maxn 1100005
ll cnt[maxn];
int main()
{
    int n = read(),k = read();
    // printf("1<<20=%d\n",1<<20);
    char ch[25];
    while(scanf("%s",ch)!=EOF){
        int sta = 0;
        int len = strlen(ch);
        F3(i,0,len-1){
            sta |= 1<<(ch[i]-'a');
        }
        cnt[sta]++;
    }
    //1048576
    ll ans = 0;
    int ss = 1<<k;
    F3(i,0,ss){
        if(!cnt[i]) continue;
        F3(j,0,ss)
        if(i&j == ss-1)
        ans += cnt[i]*cnt[j];
    }
    write(ans),putchar('\n');
    return 0;
}