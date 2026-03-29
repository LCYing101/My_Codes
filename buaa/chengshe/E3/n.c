#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double a, b, c, x1, _y1, x2, y2;
void init()
{
    scanf("%lf %lf %lf %lf %lf %lf %lf", &a, &b, &c, &x1, &_y1, &x2, &y2);
}
void no_k()
{
    printf("1 (%.2lf,%.2lf)\n", x1, a * x1 * x1 + b * x1 + c);
}
void y_k()
{
    double k = (_y1 - y2) / (x1 - x2), m = (x1 * y2 - x2 * _y1) / (x1 - x2);
    b -= k, c -= m;
    if (a == 0 && b == 0 && c == 0)
    {
        printf("-1\n");
        return;
    }
    else if (a == 0 && b == 0)
    {
        printf("0\n");
        return;
    }
    else if (a == 0)
    {
        double jie1=-c/b;
        printf("1 (%.2lf,%.2lf)\n", jie1,a * jie1 * jie1 + (b + k) * jie1 + (c + m));
        return;
    }
    double delta = b * b - 4 * a * c;
    if (delta >= -eps && delta <= eps)
    {
        double jie1=(-b) / (2 * a);
        printf("1 (%.2lf,%.2lf)\n", jie1, a * jie1 * jie1 + (b + k) * jie1 + (c + m));
    }
    else if (delta < 0)
        printf("0\n");
    else
    {
        double jie1 = (-b - sqrt(delta)) / (2 * a), jie2 = (-b + sqrt(delta)) / (2 * a);
        if (jie1 > jie2)
        {
            double temp = jie1;
            jie1 = jie2, jie2 = temp;
        }
        printf("2 (%.2lf,%.2lf) (%.2lf,%.2lf)\n", jie1, a * jie1 * jie1 + (b + k) * jie1 + (c + m), jie2, a * jie2 * jie2 + (b + k) * jie2 + (c + m));
    }
}
void solve()
{
    init();
    if (x1 == x2)
        no_k();
    else
        y_k();
}
int main()
{
    int tt;
    scanf("%d", &tt);
    while (tt--)
    {
        solve();
    }
    return 0;
}