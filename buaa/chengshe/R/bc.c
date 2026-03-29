#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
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
ll p[1000010], pow2[1000050];
const ll MOD = 998244853;

int main()
{
    ll n = read();
    F(n)
    p[i] = read();
    pow2[0] = 1;
    F(n + 10)
    pow2[i] = (pow2[i - 1] << 1) % MOD;
    ll ans = 0;
    if (n >= 2)
        for (ll i = 1; i <= n; i++)
        {
            ll xs = ((ll)(i + 1) * pow2[n - 2]) % MOD;
            ans += xs * p[i] % MOD;
            // printf("xs[%d]=%lld\n", i, xs);
            ans %= MOD;
        }
    else
    {
        for (ll i = 1; i <= n; i++)
        {
            ll xs = (((ll)(i + 1) * pow2[n]) / pow2[2]) % MOD;
            ans += xs * p[i] % MOD;
            // printf("xs[%d]=%lld\n", i, xs);
            ans %= MOD;
        }
    }
    ans += (ll)6 * pow2[n] % MOD;
    ans %= MOD;
    ans += MOD;
    ans %= MOD;
    write(ans), putchar('\n');
    return 0;
}