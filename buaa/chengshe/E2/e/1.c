#include<stdio.h>
int n,k,a[105];
int main(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=k;i++){
        int t;
        scanf("%d",&t);
        a[t] = 0;
    }
    for(int i=1;i<=n;i++) printf("%d ",a[i]);
    printf("\n");
    return 0;
}