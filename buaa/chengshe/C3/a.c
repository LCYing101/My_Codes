#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int t;
unsigned int a,b;
int main()
{
    scanf("%d",&t);
    F(t){
        scanf("%u%u",&a,&b);
        printf("%u %u %u %u %u %u\n",~a,a&b,a|b,a^b,a<<b,a>>b);
    }
       return 0;
}