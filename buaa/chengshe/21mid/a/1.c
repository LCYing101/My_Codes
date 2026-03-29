#include<stdio.h>

int main(){
    char t;
    scanf("%c",&t);
    if(t>='a'&&t<='z') printf("Lowercase letter QAQ..\n");   
    else if(t>='A'&&t<='Z') printf("Capital! \\^ ^/\n");
    else if(t>='0'&&t<='9') printf("! Number !\n");
    else printf("I can't read.\n");
    return 0;
}