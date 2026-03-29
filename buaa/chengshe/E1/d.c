#include<stdio.h>
int main(){
    int t,ans=0;
    scanf("%d",&t);
    while(t>=5){
        int temp=t/5;
        ans+=temp;
        t%=5;
        t+=temp;
    }
    printf("%d\n",ans);
    return 0;
}