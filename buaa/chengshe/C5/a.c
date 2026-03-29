#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int main()
{
    int n,a,b;
    scanf("%d",&n);
    while(n--){
    scanf("%d%d",&a,&b);
    printf("%.5lf\n",pow((double)a,1.000/(double)b));
    }
    return 0;
}