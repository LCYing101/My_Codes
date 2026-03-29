#include<stdio.h>
typedef long long ll;
long long n,z_h,z_m,z_s;
long long sum_h,sum_m,sum_s;
int main(){
    scanf("%lld",&n);
    scanf("%lld:%lld:%lld",&z_h,&z_m,&z_s);
    while(n--){
        long long h1,h2,m1,m2,s1,s2;
        ll t1,t2,t3;
        scanf("%lld:%lld:%lld",&h1,&m1,&s1);
        scanf("%lld:%lld:%lld",&h2,&m2,&s2);
        t1=h2-h1,t2=m2-m1,t3=s2-s1;
        while(t3<0){t2--;t3+=60;}
        while(t3>=60){t2++;t3-=60;}
        while(t2<0){t1--;t2+=60;}
        while(t2>=60){t1++;t2-=60;}
        if(t1>=10) printf("%lld:",t1);
        else printf("0%lld:",t1);
        if(t2>=10) printf("%lld:",t2);
        else printf("0%lld:",t2);
        if(t3>=10) printf("%lld ",t3);
        else printf("0%lld ",t3);
        int flag=0;
        if(t1>z_h) flag=1;
        else if(t1==z_h&&t2>z_m) flag=1;
        else if(t1==z_h&&t2==z_m&&t3>=z_s) flag=1;
        if(flag) printf("Yes!\n");
        else printf("No~555~\n");
    }
    return 0;
}