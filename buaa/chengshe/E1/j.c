#include<stdio.h>
typedef long long ll;
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define cin(i) scanf("%lld",&i)
#define cout(i) printf("%lld",&i)
int gcd(int a, int b) // 最大公约数
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}
int main(){
    ll a,b,c,d;
    cin(a);cin(b);cin(c);cin(d);

    ll p,q,t_p;
    p=a*d-b*c;
    q=b*d;
    if(p<0) t_p = -p;
    
    ll t=gcd(t_p,q);
    p/=t,q/=t;
    if(q == 1) printf("%lld",&p);
    else printf("%lld/%lld",p,q);
    printf("\n");
    return 0;
}