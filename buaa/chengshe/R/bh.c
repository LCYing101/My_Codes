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
ll cnt[2000];
int main()
{
    ll n = read();
    ll tmp;
    F(n)
    {
        tmp = read();
        ll ws = 0, crt;
        while (tmp > 0)
        {
            crt = tmp % 10;
            ws |= 1 << crt;
            tmp /= 10;
        }
        cnt[ws]++;
        // printf("cnt[%lld]=%lld\n",ws,cnt[ws]);
    }
    ll ans = 0;
    for (int i = 1; i <= 1022; i++)
    {
        if(!cnt[i]) continue;
        for (int j = 1; j <= 1022; j++)
        {
            if(!cnt[j]) continue;
            if ((i | j) == 1023){
                // printf("i=%d j=%d i|j=%d\n",i,j,i|j);
                ans += cnt[i] * cnt[j];
            }
        }
    }
    ans /= 2;
    //除了cnt[1023] 还有 n-cnt[1023]
    //ans += (n-cnt[1023])*cnt[1023] +
    ll t = cnt[1023];
    ans += (n-t)*t + (t*(t-1))/2;
    write(ans), putchar('\n');
    return 0;
}