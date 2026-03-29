#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 4294967296
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define uint unsigned int
typedef long long ll;
uint f(uint x){
    return ((x+2)*x%MOD+9)%MOD;
}
uint g(uint x){
    return (f(x)%MOD+f(2*f(x+3)%MOD)%MOD+3*x%MOD)%MOD;
}
uint h(uint x,uint y){
    return ((g((f(x)+y)%MOD) + f(3*g((4*x+y)%MOD))%MOD + g(f(f(x-y)))))%MOD;
}
int main()
{
    int tt;
    uint a,b;
    scanf("%d",&tt);
    while(tt--){
        scanf("%u%u",&a,&b);
        printf("%u\n",h(a,b));
    }
    return 0;
}