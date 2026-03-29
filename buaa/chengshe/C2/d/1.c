#include<stdio.h>
long long n,a[1005];
int main(){
    scanf("%lld",&n);
    for(int i=1;i<=n;i++)
    scanf("%lld",&a[i]);
    for(int i=n;i>=1;i--)
    printf("%lld ",a[i]);
    printf("\n");
    return 0;
}