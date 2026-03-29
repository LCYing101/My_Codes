#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
char cls[30], nm[100];
void solve()
{
    scanf("%s",cls);
    if(cls[0]=='l')
    scanf("%s %s", cls, nm);
    else scanf("%s",nm);
    char class = cls[0];
    ll bt, ans = 0;
    if (class == 'c')
        bt = 1;
    else if (class == 's')
        bt = 2;
    else if (class == 'i')
        bt = 4;
    else if (class == 'l')
        bt = 8;
    int len = strlen(nm), p1, p2;
    F3(i, 0, len - 1)
    {
        if (nm[i] == '[')
            p1 = i;
        else if (nm[i] == ']')
            p2 = i;
    }
    for (int i = p1 + 1; i < p2; i++)
    {
        ans = ans * 10 + (ll)(nm[i] - '0');
    }
    ans *= bt;
    if(ans>=1073741824) {
        ll gb=ans/1073741824;
        printf("%lldGB ",gb);
        ans-=gb*1073741824;
    }
    if(ans>=1048576){
        ll mb = ans / 1048576;
        printf("%lldMB ",mb);
        ans-=mb*1048576;
    }
    if(ans>=1024){
        ll kb = ans/1024;
        printf("%lldKB ",kb);
        ans-= kb*1024;
    }
    if(ans!=0)
    printf("%lldB",ans);
    putchar('\n');
}
int main()
{
    int tt = read();
    while (tt--)
    {
        solve();
    }
    return 0;
}