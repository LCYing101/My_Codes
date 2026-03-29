#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int t, a[70];
    ll two[70];
    two[0] = 1;
    F(60)
    two[i] = 2 * two[i-1];
    scanf("%d", &t);
    while (t--)
    {
        memset(a, 0, sizeof(a));
        int n, cnt = 0;
        scanf("%d", &n);
        while (n != 0)
        {
            if (n & 1)
                a[cnt] = 1;
            cnt++;
            n >>= 1;
        }
        for (int i = cnt; i >= 0; i--)
        {
            if (a[i])
                printf("%lld ", two[i]);
        }
        printf("\n");
    }
    return 0;
}