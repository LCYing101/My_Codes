#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a, b;
int main()
{
    scanf("%lld %lld", &a, &b);
    ll temp = a / b;
    if (a % b == 0 || a == 0)
    {
        printf("%lld %lld\n", temp, temp);
        return 0;
    }
    if (a * b > 0)
    {
        if (a < 0 && b < 0)
            a = -a, b = -b;
        printf("%lld %lld\n", a / b, (a + b - 1) / b);
    }
    else
    {
        printf("%lld %lld\n", temp - 1, temp);
    }
    return 0;
}