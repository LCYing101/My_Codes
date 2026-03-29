#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int b,c;
void solve(){
    scanf("%d%d",&b,&c);
    int tmp=(b-c)>>1,a=0;
    if(b<c||(b-c)&1) {printf("Designant.\n");return ;}
    int cnt=0,flag=1;
    while(tmp>0||c>0){
        int t1=tmp&1,t2=c&1;
        if(t1&t2) flag=0;
        if(t1|t2){
            a|=(1<<cnt);
        }
        tmp>>=1,c>>=1,cnt++;
    }
    // printf("B-A=%d\n",b-a);
    if(flag)
    printf("%d\n",a);
    else printf("Designant.\n");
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