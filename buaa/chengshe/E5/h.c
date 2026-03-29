#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define F(n) for (int i = 1; i <= n; i++)
typedef long long ll;
ll _abs(ll a){
    if(a>=0) return a;
    return -a;
}
int main()
{
    int n;
    scanf("%d\n", &n);
    ll x0, y0, x1, y1, x2, y2;
    ll sum = 0;
    scanf("(%lld,%lld)\n(%lld,%lld)\n", &x0, &y0, &x1, &y1);
    F(n - 2)
    {
        scanf("(%lld,%lld)\n", &x2, &y2);
        ll tx = x2 - x0, ty = y2 - y0, dx = x1 - x0, dy = y1 - y0;
        sum += _abs(tx * dy - dx * ty);
        x1 = x2, y1 = y2;
    }
    if(sum%2) printf("%lld.5\n",sum/2);
    else printf("%lld.0\n",sum/2);
    return 0;
}