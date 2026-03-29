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
int k;
char ch[1500];
void solve()
{
    k = read();
    // getchar();
    // fgets(ch,1020,stdin);
    gets(ch);
    int len = strlen(ch);
    if (ch[len - 2] == '\r' || ch[len - 2] == '\n')
        ch[len - 2] = '\0', len -= 2;
    else if (ch[len - 1] == '\r' || ch[len - 1] == '\n')
        ch[len - 1] = '\0', len--;
    for(int i = len-k;i<=len-1;i++){
        putchar(ch[i]);
    }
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