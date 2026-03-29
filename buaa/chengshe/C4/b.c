#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
double pi = 0;
int n;
int main()
{
    scanf("%d",&n);
    for(double i=0;i<n;i++){
        if((int)i%2 == 0)
        pi+=4.000*(1.0/(2.0*i+1.0));
        else pi-=4.000*(1.0/(2.0*i+1.0));
    }
    printf("%.9lf\n",pi);
    return 0;
}