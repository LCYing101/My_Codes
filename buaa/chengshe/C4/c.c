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
    int n,m;
    scanf("%d%d",&n,&m);
    F3(i,1,n)
    {
        F3(j,1,m){
            printf("%d ",i*j*(i+j));
        }
        printf("\n");
    }
    return 0;
}