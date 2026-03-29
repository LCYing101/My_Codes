#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    ll x;
    while (~scanf("%lld", &x))
    {
        if (x == 1)
        {
            printf("Ahh\n");
            continue;
        }
        ll t = 1;
        for (int i = 0; i <= 32; i++)
        {
            t <<= 1;
            if (t == x)
            {
                printf("Ahh\n");
                break;
            }
            if (t > x)
            {
                printf("Hoy!\n");
                break;
            }
        }
    }
    return 0;
}