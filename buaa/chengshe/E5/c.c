#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double dis2(double x1, double y1, double z1, double x2, double y2, double z2)
{
    return ((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2));
}
double dis(double x1, double y1, double z1, double x2, double y2, double z2)
{
    return sqrt(dis2(x1, y1, z1, x2, y2, z2));
}
void sovle()
{
    int xa, ya, za, xb, yb, zb, xc, yc, zc;
    scanf("%d%d%d %d%d%d %d%d%d",&xa,&ya,&za,&xb,&yb,&zb,&xc,&yc,&zc);
    double _cos = (dis2(xa,ya,za,xb,yb,zb)+dis2(xb,yb,zb,xc,yc,zc)-dis2(xa,ya,za,xc,yc,zc))/(2*dis(xa,ya,za,xb,yb,zb)*dis(xb,yb,zb,xc,yc,zc));
    printf("%.5lf\n",acos(_cos));
}
int main()
{
    int t;
    scanf("%d", &t);
    while (t--)
    {
        sovle();
    }
    return 0;
}