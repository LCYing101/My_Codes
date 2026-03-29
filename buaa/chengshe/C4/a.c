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
    int a,t;
    while(scanf("%d%d",&a,&t)!=EOF){
        int v=a*t;
        if(v>=16700) printf("3\n");
        else if(v<16700&&v>=11200) printf("2\n");
        else if(v<11200&&v>=7900) printf("1\n");
        else printf("<1\n");
    }
    return 0;
}