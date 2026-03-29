#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll solve(ll a){
    ll ans=0;
    while(a>0){
        ans+=a%10;
        a/=10;
    }
    if(ans<10) return ans;
    return solve(ans);
}
int main()
{
    int tt;
    scanf("%d",&tt);
    while(tt--){
        char temp='\n';
        ll ans=0;
        while(temp=='\r'||temp=='\n') temp=getchar();
        while(temp>='0'&&temp<='9'){
            ans+=(int)(temp-'0');
            temp=getchar();
        }
        printf("%lld\n",solve(ans));
    }
    return 0;
}