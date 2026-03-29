#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a, b, n, f[120];
int main()
{
    memset(f, 0, sizeof(f));
    scanf("%lld%lld%lld", &a, &b, &n);
    f[0] = a / b, a %= b; // f[0]是整数部分
    for (int i = 1; i <= n + 1; i++)
    {
        if (a == 0)
            break;
        a *= 10;
        f[i] = a / b, a %= b;
    }
    if (f[n + 1] >= 5)
    {
        f[n]++;
        for (int j = n; j >= 1; j--)
        {
            if (f[j] <= 9)
                break;
            if (f[j] >= 10)
                f[j - 1]++, f[j] -= 10;
        }
    }
    printf("%lld.", f[0]);
    F3(i, 1, n)
    printf("%lld", f[i]);
    printf("\n");
    return 0;
}