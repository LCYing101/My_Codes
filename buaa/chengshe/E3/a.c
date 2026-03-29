#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a,b,c,x;
int main()
{
    scanf("%lld%lld%lld%lld",&a,&b,&c,&x);
    printf("%lld\n",a*x*x+b*x+c);
    return 0;
}