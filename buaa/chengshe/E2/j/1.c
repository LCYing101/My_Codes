#include<stdio.h>
#include<string.h>
#include<math.h>
#define MOD 998244353
#define F(n) for(int i=1;i<=n;i++)
#define F3(i,s,t) for(int i=s;i<=t;i++)
typedef long long ll;
ll n,f[200005][2];
int main(){
    scanf("%lld",&n);
    f[3][1]=4,f[3][0]=6;
    F3(i,4,n){
        f[i][1] = f[i-1][0] % MOD;
        f[i][0] = f[i-1][1] + f[i-1][0];
        f[i][0]%=MOD;
    }
    printf("%lld\n",(f[n][0]+f[n][1])%MOD);
    return 0;
}