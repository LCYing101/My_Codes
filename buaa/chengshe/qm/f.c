#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
// 视频md5生成：md5sum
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
char s[200005], dy[500];
void solve()
{
    scanf("%s", s);
    int len = strlen(s);
    int l = 0, r = len - 1;
    bool flag = 1;
    while (l <= r)
    {
        if (dy[s[l]] == s[r])
        {
            l++, r--;
        }
        else
        {
            flag = 0;
            break;
        }
    }
    if(flag) printf("yes\n");
    else printf("no\n");
}
int main()
{
    dy['b'] = 'd', dy['d'] = 'b', dy['p'] = 'q', dy['q'] = 'p';
    dy['o'] = 'o', dy['v'] = 'v', dy['w'] = 'w', dy['x'] = 'x';
    int tt = read();
    while (tt--)
        solve();
    return 0;
}