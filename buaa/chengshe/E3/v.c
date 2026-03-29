#include <stdio.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int t;
double g, v0;
double up[2005], down[2005];
void init()
{
    scanf("%d%lf%lf", &t, &g, &v0);
    getchar();
    char temp;
    F(t)
    {
        scanf("%c", &temp);
        if (temp > '0' && temp <= '9')
            up[i] = (double)(temp - '0') * 10;
        else
            up[i] = 100;
        // printf("up[%d]=%d\n",i,up[i]);
    }
    getchar();
    F(t)
    {
        scanf("%c", &temp);
        if (temp > '0' && temp <= '9')
            down[i] = -(double)(temp - '0') * 10;
        else
            down[i] = -100;
        // printf("down[%d]=%d\n",i,down[i]);
    }
    getchar();
}
int check(int i, double y)
{
    if (y > up[i]+eps || y < down[i]-eps)
        return 1;
    return 0;
}
void solve()
{
    init();
    char temp;
    double y = 0.000, v = 0.000;
    int cnt = 0;
    F(t)
    {             // 判断三个点 起点y 可能的最高点ym 终点y+ delta y
        if (check(i, y))
        {
            printf("Failed! (%d)\n", i);
            return;
        }
        ///////
        scanf("%c", &temp);
        double ym;//可能最大值
        if (temp == '.')
        {
            if (v > 0 + eps && v < g + eps)//判断中途可能有最大高度
                ym = y + v * v / (2 * g);
            else
                ym = y;
            // y可能的最高点
            y += v - g / 2, v -= g;
            if (check(i, y) || check(i, ym))
            {
                printf("Failed! (%d)\n", i);
                return;
            }
        }
        else
        {
            cnt++, v = v0;
            if (v > 0 + eps && v < g + eps)
                ym = y + v * v / (2 * g);
            else
                ym = y;
            y += v - g / 2, v -= g;
            if (check(i, y) || check(i, ym))
            {
                printf("Failed! (%d)\n", i);
                return;
            }
        }
        // printf("i=%d y=%lf ym=%lf\n", i, y,ym);
    }
    printf("Alive! (%d)\n", cnt);
}
int main()
{
    solve();
    return 0;
}