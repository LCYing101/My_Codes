#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll l[60];
int main()
{
    int n;
    scanf("%d",&n);
    l[0] =2 ,l[1] = 1;
    F3(i,2,50){
        l[i] = l[i-1] + l[i-2];
    }
    F(n){
        int a;
        scanf("%d",&a);
        printf("%lld\n",l[a]);
    }
    return 0;
}