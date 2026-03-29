#include<stdio.h>
int n,x,cnt=0;
int main(){
    int t;
    scanf("%d%d",&n,&x);
    for(int i=1;i<=n;i++){
        scanf("%d",&t);
        if(t>x) cnt++;
    }
    printf("%d\n",cnt+1);
    return 0;
}