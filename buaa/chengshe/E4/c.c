#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int pin[]={0,0,31,59,90,120,151,181,212,243,273,304,334,365};

void solve(){
    int y,m,d;
    scanf("%d%d%d",&y,&m,&d);
    if((y%4==0&&y%100!=0)||y%400==0){
        if(m<=2) printf("%d\n",pin[m]+d);
        else printf("%d\n",pin[m]+d+1);
    }
    else printf("%d\n",pin[m]+d);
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