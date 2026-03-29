#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll qpow(ll a, long long b, ll p)
{
    ll ans = 1;
    ll base = a;
    while (b > 0)
    {
        if (b & 1)
        {
            ans = ans * base % p;
        }
        base = base * base % p;
        b >>= 1;
    }
    return ans;
}
ll gcd(ll a,ll b){
    if(b==0) return a;
    return gcd(b,a%b);
}
void solve(){
    ll a,b,c,d;
    scanf("%lld%lld%lld%lld",&a,&b,&c,&d);
    printf("a^b=%lld\nc^d=%lld\n",qpow(a,b,MOD),qpow(c,d,MOD));
    printf("%lld\n",gcd(qpow(a,b,MOD),qpow(c,d,MOD)));
}
int main()
{
    int tt;
    scanf("%d",&tt);
    while(tt--){
        solve();
    }
    return 0;
}