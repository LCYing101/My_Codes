#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a[105][105];
int main()
{
    int m;
    scanf("%d",&m);
    F3(i,1,m){
        F3(j,1,m){
            scanf("%lld",&a[i][j]);
        }
    }
    F3(i,1,m){
        F3(j,1,m){
            printf("%lld ",a[i][j]+a[j][i]);
        }
        printf("\n");
    }
    return 0;
}