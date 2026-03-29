#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll dp[50],two,n,w[70];
int main()
{
    dp[1]=1,two=2;
    F3(i,2,33) dp[i]=2*dp[i-1]+two,two<<=1;
    int tt;
    scanf("%d",&tt);
    while(tt--){
        ll ans=0;
        scanf("%lld",&n);
        int cnt=0;
        while(n>0){
            w[cnt++]=n&1;
            n>>=1;
        }
        int cnt_1=0;
        for(int i=cnt-1;i>=0;i--){
            if(w[i]) ans+=dp[i]+(cnt_1++)*(1<<i);
        }
        printf("%lld\n",ans);
    }
    return 0;
}