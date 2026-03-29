#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define maxn 100005
typedef long long ll;
int main()
{
    int tt,temp;
    scanf("%d",&tt);
    while(tt--){
        scanf("%d",&temp);
        if(temp%6 == 0){
            printf("Tom wins\n");
        }
        else printf("Jerry wins \n");
    }
    return 0;
}