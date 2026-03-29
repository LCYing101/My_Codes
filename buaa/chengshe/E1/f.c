#include<stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        int t,temp;
        scanf("%d",&t);
        temp=t/1000;
        if(temp%10 == 1) printf("chuanyuan ");
        else printf("shie ");
        t-=temp*1000;
        // printf("%d\n",t);
        if(t>=100) printf("%d\n",t);
        else if(t>=10) printf("0%d\n",t);
        else printf("00%d\n",t);
    }
    return 0;
}