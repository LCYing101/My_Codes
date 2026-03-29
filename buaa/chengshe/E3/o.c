#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define LL_MAX 9223372036854775807
typedef long long ll;
ll read()
{
    ll x = 0, f = 1;
    ll c = getchar();
    while (c > '9' || c < '0')
    {
        if (c == '-')
            f = -f;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
        x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * f;
}
int main()
{
    ll t,l,r,ans;
    scanf("%lld",&t);
    while(t--){
        l=read(),r=read();
        ans=0;
        // //这是改后
        // ll p=1;
        // while(l+p<r){
        //     p<<=1;
        //     ans=(ans<<1)+1;
        // }
        for(ll i=0;i<=62;i++){
            if(l>LL_MAX-(1<<i)) break;//防溢出
            if(l+(1<<i)<=r) ans|=(l+(1<<i));
            else break;
            
        }
        printf("%lld\n",ans|l|r);
    }
    return 0;
}