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
int m[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int main()
{
    ll x1, x2;
    while (scanf("%lld %lld", &x1, &x2) != EOF)
    {
        ll cnt = 0;
        for (ll i = 3163; i <= 9999; i++)
        {
            ll sum = i*i;
            if (sum >= x1 && sum <= x2)
            {
                int day = sum % 100, month = (sum) / 100 % 100, year = (sum) / 10000;
                if (month <= 12 && month >= 1)
                {
                    if (year % 400 == 0 || (year % 4 == 0 && year % 100))
                        m[2] = 29;
                    else
                        m[2] = 28;
                    if (day >= 1 && day <= m[month])
                        cnt++;
                }
                // write(i),putchar(' ');
            }
        }
        // putchar('\n');
        write(cnt), putchar('\n');
    }
    // write(4489*4489);
    return 0;
}