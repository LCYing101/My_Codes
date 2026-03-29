#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll h,f,t,_pow[40];
ll min(ll a,ll b){
    if(a<b) return a;
    return b;
}

int main()
{
    _pow[0]=1;
    F(30) _pow[i]=_pow[i-1]*2;
    scanf("%lld%lld%lld",&h,&f,&t);//s=x+t
    //x=4*y
    ll x,y;
    if(h<=5){
        y=min(f*_pow[2+h],2000);
    }
    else{
        if(h>=6&&h<=7) y=3000;
        else if(h>=8&&h<=10) y=4000;
        else if(h>=11&&h<=12) y=6000;
        else if(h>=13) y=8000;
    }
    x=4*y;
    ll s=x+t;
    printf("%lld\n",s);
    return 0;
}