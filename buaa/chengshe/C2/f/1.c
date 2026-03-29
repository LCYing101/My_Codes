#include <stdio.h>

int main()
{
    char c;

    while (scanf("%c", &c) != EOF)
    {
        if((c>='a'&&c<='z')){//第 c-'a'+1 个
            printf("%c",'Z'-c+'a');
        }
        else if((c>='A'&&c<='Z')){
            printf("%c",'z'-c+'A');
        }
        else printf("%c",c);
    }
    printf("\n");
    return 0;
}