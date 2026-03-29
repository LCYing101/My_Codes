#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, q;
ll a[1005];
int main()
{
    scanf("%d%d", &n, &q);
    F(n)
    scanf("%lld", &a[i]);
    F(q)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        // for(int i=1;i<=n;i++) printf("%lld ",a[i]);
        if (op == 1&&x!=y)
        {
                a[x] = a[y];
        }
        else if (op == 2&&x!=y)
        {
            ll t = a[x];
            a[x] = a[y];
            a[y] = t;
        }
        else if (op == 3)
        {
            a[x] += y;
        }
        else if (op == 4)
        {
            a[x] = y;
        }
        else if (op == 5)
        {
            // for(int i=1;i<=n;i++) printf("%lld ",a[i]);
            printf("%lld\n", a[x] - a[y]);
        }
        else if (op == 6)
        {
            ll sum = 0;
            for (int i = x; i <= y; i++)
                sum += a[i];
            printf("%lld\n", sum);
        }
    }
    return 0;
}