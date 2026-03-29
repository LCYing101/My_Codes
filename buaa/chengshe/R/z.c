#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 993244853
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
int cnt[3000005], pre[3000005];
ll dp[3000005];
int main()
{
    ll n = read();
    ll tmp;
    F(n)
    {
        tmp = read();
        cnt[tmp]++;
    }
    F(n)
    {
        pre[i] = pre[i - 1] + cnt[i];
        if (pre[i] > i)
        {
            printf("0\n");
            return 0;
        }
    }
    F(n)
    {
        // dp[i] = dp[i-1] + (i-pre[i-1])*(i-pre[i-1]-1)*...*()
        if (!cnt[i] || (pre[i - 1] == i - 1 && i != 1))
        {
            dp[i] = dp[i - 1];
            continue;
        }
        ll temp = 1; // A(cnt[i] i-pre[i-1])
        F3(j, 0, cnt[i] - 1)
        {
            temp *= (i - pre[i - 1] - j);
            temp %= MOD;
        }
        dp[i] = (dp[i - 1] + temp) % MOD;
    }
    write(dp[n]), putchar('\n');
    return 0;
}