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
ll to[100005];
char ch[100005][25];
int main()
{
    ll n = read(), m = read();
    F(n)
    {
        to[i] = read();
        scanf("%s\n", ch[i]);
        // printf("s=%s %d\n",ch[i],strlen(ch[i]));
    }
    F(m)
    {
        ll a = read();
        ll l = 1, r = n, mid, ans;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            if (to[mid] <= a)
                l = mid + 1, ans = mid;
            else
                r = mid - 1;
        }
        if(to[ans] == a) puts(ch[ans]);
        else printf("Not find!\n");
    }
    return 0;
}