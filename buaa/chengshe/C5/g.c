#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll n;
ll p[35];
ll aa[10] = {0, 4, 5, 6, 7, 7, 8, 9, 10};
ll a(ll k, ll n)
{
    if (k == 4)
        return aa[n];
    if (k <= 1)
        return k;
    if (n > (p[k-2]))
        return a(k - 1, n - (p[k-2])) + k;
    else
        return a(k - 1, n) + 1;
}
int main()
{
    scanf("%lld", &n);
    p[0] = 1;
    F3(i, 1, 32)
    p[i] = 2 * p[i - 1];
    if (n == 0)
    {
        printf("0\n");
        return 0;
    }
    ll k = 0;
    while (n >= p[k])
        k++;
    if (p[k] > n)
        k--;
    n -= p[k] - 1;
    printf("%lld\n", a(k + 1, n));
    return 0;
}