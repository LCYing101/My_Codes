#include<stdio.h>

int main(){
    int t;
    while(scanf("%d",&t) != EOF){
        if((t>='a' && t<='z')||(t>='A'&&t<='Z')||(t>='0' && t<='9'))
        printf("Lingliang likes %c!\n",t);
        else printf("Ewww\n");
    }
    return 0;
}