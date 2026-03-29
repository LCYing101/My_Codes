#include<stdio.h>
int n,a[105];
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    printf("a[]={");
    for(int i=n;i>1;i--) printf("%d,",a[i]);
    printf("%d};\n",a[1]);
    return 0;
}