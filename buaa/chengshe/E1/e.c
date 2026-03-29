#include<stdio.h>
int main(){
    int n,m;
    scanf("%d%d",&n,&m);
    if(m!=0)
    printf("%d\n",n%m);
    else printf("%d\n",n);
    return 0;
}