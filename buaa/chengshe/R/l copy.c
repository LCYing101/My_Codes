#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
double f(double A, double B, double C, double D, double x) {
    return A * exp(x) + B * pow(x, 3) + C * x + D;
}

double derf(double A, double B, double C, double x) {
    return A * exp(x) + 3 * B * pow(x, 2) + C;
}

double New_ton(double A, double B, double C, double D, double x0, double _eps) {
    double x1 = x0 - f(A, B, C, D, x0) / derf(A, B, C, x0);
    while (fabs(x1 - x0) >= eps) {
        x0 = x1;
        x1 = x0 - f(A, B, C, D, x0) / derf(A, B, C, x0);
    }
    return x1;
}
int main()
{
    double a,b,c,d;
    scanf("%lf%lf%lf%lf",&a,&b,&c,&d);
    printf("%.6lf\n",New_ton(a,b,c,d,0,eps));
    return 0;
}