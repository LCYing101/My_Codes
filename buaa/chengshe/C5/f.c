#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int isf[5005];
int main()
{
    F(5000)
    {
        int temp = i;
        while (temp > 0)
        {
            if (temp % 10 == 5)
            {
                isf[i] = 1;
                break;
            }
            temp /= 10;
        }
    }
    int n;
    scanf("%d", &n);
    if (n == 0)
    {
        printf("1\n");
        return 0;
    }
    ll ans = 0;
    F3(a, 0, n)
    {
        F3(b, a, n)
        {
            int c = n - a - b;
            if (c >= b && !isf[a] && !isf[b] && !isf[c]) ans++;
        }
    }
    printf("%lld\n",ans);
    return 0;
}