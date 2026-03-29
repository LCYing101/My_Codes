#include<stdio.h>

int main(){
    int k,cnt=0;
    scanf("%d",&k);   
    while(k!=1&&cnt<99){
        printf("%d\n",k);
        cnt++;
        if(k%2 == 0){
            k/=2;
        }
        else k=3*k+1;
    }
    printf("%d\n",k);
    return 0;
}