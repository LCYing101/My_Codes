#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double a, b, c, delta;
double sqrt(double x)
{
    if (x < 0)
        return -1; // 负数没有实数平方根
    if (x == 0)
        return 0;
    double y = x / 2.0;
    double epsilon = 1e-6;
    while (fabs(y * y - x) > epsilon)
    {
        y = 0.5 * (y + x / y);
    }
    return y;
}
int main()
{
    scanf("%lf%lf%lf", &a, &b, &c);
    delta = b * b - 4 * a * c;
    // printf("delta=%lf\n",delta);
    if (a == 0 && b == 0 && c == 0)
    {
        printf("Infroots\n");
        return 0;
    }
    else if (a == 0 && b != 0)
        printf("Just one root: %.2lf\n", -c / b);
    else if (a == 0 && b == 0 && c != 0)
    {
        printf("No Root\n");
    }
    if (a != 0)
    {
        // printf("abs=%lf\n",abs(delta));
        if (delta <= eps && delta >= -eps)
            printf("The same two roots: %.2lf\n", -b / 2 * a);
        else if (delta < 0)
            printf("No Root\n");
        else
        {
            double x1, x2, temp;
            x1 = (-b + sqrt(delta)) / 2 * a, x2 = (-b - sqrt(delta)) / 2 * a;
            if (x1 < x2)
            {
                temp = x1;
                x1 = x2;
                x2 = temp;
            }
            printf("%.2lf %.2lf\n", x1, x2);
        }
    }
    return 0;
}