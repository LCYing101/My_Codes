#include<stdio.h>
#include<string.h>
#include<math.h>
#define eps 1e-9
#define F(n) for(int i=1;i<=n;i++)
#define F3(i,s,t) for(int i=s;i<=t;i++)
typedef long long ll;
ll atk,pen;
double cr,cd,pr;
void solve(){
    double ans1,ans2;
    scanf("%lld%lf%lf%lf%lld",&atk,&cr,&cd,&pr,&pen);
    ans1=atk*(1+cr*cd)/(1+(952.8*(1-pr)-pen)/794);
    scanf("%lld%lf%lf%lf%lld",&atk,&cr,&cd,&pr,&pen);
    // printf("%lld %lf %lf %lf %lld\n",atk,cr,cd,pr,pen);
    ans2=atk*(1+cr*cd)/(1+(952.8*(1-pr)-pen)/794);
    if(ans2>ans1) printf("YE5\n");
    else printf("N0\n");
}
int main(){
    int q;
    scanf("%d",&q);
    // printf("q=%d\n",q);
    F(q){
        solve();
    }
    return 0;
}