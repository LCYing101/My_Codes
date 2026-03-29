#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double log(double x)
{

    if (x <= 0)
    {

        return -1; // Logarithm of non-positive number is undefined
    }

    double result = 0.0;

    double term = (x - 1) / (x + 1);

    double term_squared = term * term;

    double numerator = term;

    int denominator = 1;

    for (int i = 0; i < 1000; ++i)
    {

        result += numerator / denominator;

        numerator *= term_squared;

        denominator += 2;
    }

    return 2 * result;
}
int main()
{
    ll n, m;
    scanf("%lld%lld", &n, &m);
    if (n == 1)
    {
        printf("0\n");
        return 0;
    }
    double temp = log((double)n) / log((double)(m + 1));
    ll ans;
    if (temp <= (double)((int)temp) + eps && temp >= (double)((int)temp) - eps)
    {
        ans = (int)temp;
    }
    else
        ans = (int)temp + 1;
    printf("%lld\n", ans);
    return 0;
}