#include<stdio.h>
int main(){
    int temp,t;
    scanf("%d",&t);
    for(int i=1;i<=t;i++){
        scanf("%d",&temp);
        if(temp%2 == 1) printf("Alice\n");
        else printf("Bob\n");
    }
}