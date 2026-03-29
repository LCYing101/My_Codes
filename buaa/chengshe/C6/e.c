#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll pre[2005][2005], a[2006][2006];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    F3(i, 1, n)
    {
        F3(j, 1, m)
        {
            scanf("%lld", &a[i][j]);
            pre[i][j] =
                pre[i][j - 1] * (j != 1) +
                pre[i - 1][j] * (i != 1) - pre[i - 1][j - 1] * (i != 1) * (j != 1) + a[i][j];
        }
    }
    // F3(i, 1, n)
    // {
    //     F3(j, 1, m)
    //     printf("%lld ", pre[i][j]);
    //     printf("\n");
    // }
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int i1, j1, i2, j2;
        scanf("%d%d%d%d", &i1, &j1, &i2, &j2);
        printf("%lld\n", pre[i1-1][j1-1] + pre[i2 ][j2 ] - pre[i1-1][j2] - pre[i2][j1-1]);
    }
    return 0;
}