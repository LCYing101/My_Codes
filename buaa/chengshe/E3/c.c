#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a, b;
int main()
{
    while (scanf("%lld%lld", &a, &b) != EOF)
    {
        b = ~b;
        printf("%lld\n", a & b);
    }
    return 0;
}