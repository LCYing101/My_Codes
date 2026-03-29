#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int t,l,r;
int main()
{
    scanf("%d",&t);
    while(t--){
        int ans=0;
        scanf("%d%d",&l,&r);
        ans|=l,ans|=r;
        int cnt=0,temp=r-l;
        while(temp > 0){
            temp>>=1;
            ans|=(1 << cnt++);
        }
        printf("%d\n",ans);
    }
    return 0;
}