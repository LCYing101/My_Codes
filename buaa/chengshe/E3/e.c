#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double d1[(int)1e5 + 5], d2[(int)1e5 + 5];
// double sqrt_newton(double number)
// {

//     double tol = 0.000000001; 

//     double guess = number / 2.0; 

//     while ((guess * guess - number) > tol || (number - guess * guess) > tol)
//     {
//         guess = (guess + number / guess) / 2.0;
//     }

//     return guess;
// }
void init()
{
    memset(d1, 0, sizeof(d1));
    memset(d2, 0, sizeof(d2));
    F(100000)
    {
        if (i % 2 == 1)
            d1[i] = d1[i - 1] + 4.0 / (2.0 * (double)(i - 1.0) + 1.0);
        else
            d1[i] = d1[i - 1] - 4.0 / (2.0 * (double)(i - 1.0) + 1.0);
        d2[i] = d2[i - 1] + 8.0 / ((2.0 * ((double)i - 1.0) + 1.0) * (2.0 * ((double)i - 1.0) + 1.0));
        // printf("d1[%d]=%lf\n",i,d1[i]);
    }
}
int main()
{
    init();
    int tt, n;
    scanf("%d", &tt);
    while (tt--)
    {
        scanf("%d", &n);
        // printf("d1[%d]=%lf\n",n,d1[n]);
        double ans = d1[n] - sqrt((double)d2[n]);
        if (ans < 0) ans = -ans;
        printf("%.6lf\n", ans);
    }
    return 0;
}