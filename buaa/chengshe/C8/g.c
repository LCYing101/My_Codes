#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998442353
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
ll x[1005], y[1005];
ll c[1005][1005];
int main()
{
    F(1000)
    c[i][0] = c[i][i] = 1;
    F3(i, 2, 1000)
    {
        F3(j, 1, (i + 1) / 2)
        c[i][i - j] = c[i][j] = (c[i - 1][j] + c[i - 1][j - 1])%MOD;
    }
    ll n = read();
    ll ansx = 1, ansy = 1, ans = 0;
    F3(i, 0, n)
    x[i] = read();
    F3(i, 0, n)
    y[i] = read();
    F3(i, 0, n)
    {
        F3(j, i + 1, n)
        {
            ansx = (ansx * (x[j] - x[i])) % MOD;
            ansy = (ansy * (y[i] - y[j])) % MOD;
        }
    }
    // printf("ansx=%lld\nansy=%lld\n",ansx,ansy);
    ans = ansx * ansy % MOD;
    F3(k, 1, n-1)
    {
        ans *= c[n][k];
        ans %= MOD;
    }
    printf("%lld\n", (ans+MOD) % MOD);
    return 0;
}