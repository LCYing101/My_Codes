#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int f[70];
int main()
{
    int n;
    scanf("%d",&n);
    while(n--){
        ll a;
        scanf("%lld",&a);
        memset(f,0,sizeof(f));
        for(int i=0;i<64;i++)
        f[i] = (a>>i) & 1;
        for(int i=63;i>=0;i-=4){
            printf("%d%d%d%d ",f[i],f[i-1],f[i-2],f[i-3]);
        }
        printf("\n");
    }
    return 0;
}