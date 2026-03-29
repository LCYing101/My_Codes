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
#define rof(i, s, t) for (int i = s; i >= t; i--)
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
char s1[51000], s2[500];
ll ans[100005];
int main()
{
    ll t = read();
    scanf("\n");
    while (t--)
    {
        ans[0] = 0;
        scanf("%s%s\n", s1, s2);
        ll len1 = strlen(s1), len2 = strlen(s2);
        if(s2[len2-1] == '\r') len2--;
        // printf("%lld %lld\n",len1,len2);
        F3(i,0,len1-len2){
            ll cmp = 0;
            F3(j,0,len2-1){
                if(s2[j] == s1[i+j] || s2[j] == '*') cmp++;
                else break;
            }
            if(cmp == len2) 
            ans[++ans[0]] = i+1;
        }
        ///
        write(ans[0]),putchar('\n');
        F3(i,1,ans[0]){
            write(ans[i]),putchar(' ');
        }
        if(ans[0])
        putchar('\n');
    }
    return 0;
}