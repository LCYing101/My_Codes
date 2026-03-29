#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n,min=101,max=-1,sum;
int main()
{
    scanf("%d",&n);
    int temp;
    F(n){
        scanf("%d",&temp);
        sum+=temp;
        if(temp<min) min=temp;
        if(temp>max) max=temp;
    }
    sum-=min+max,n-=2;
    // printf("sum=%d\nn=%d\n",sum,n);
    double ans=(sum*1.00000)/(1.00000*n);
    printf("%d.%02d\n",(int)ans,(int)(ans*100)%100);
    return 0;
}