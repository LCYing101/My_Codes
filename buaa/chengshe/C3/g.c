#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int n,t,m;
    scanf("%d%d",&n,&m);
    n--;
    while(n--){
        scanf("%d",&t);
        m^=t;
    }
    printf("%d\n",m);
    return 0;
}