#include <stdio.h>
#include <string.h>
char s[200005];
int len;
int main()
{
    scanf("%s",s);
    len=strlen(s);
        // printf("%ld\n", strlen(s));
        if (len == 1)
        {
            printf("%c\n", s[0]);
        }
        for (int i = 1; i < len; i++)
        {
            if (s[i] == 'r' && (s[i - 1] == 'a' || s[i - 1] == 'e' || s[i - 1] == 'i' || s[i - 1] == 'o' || s[i - 1] == 'u'))
                s[i] = 'F';
        }
        for (int i = 0; i < len; i++)
        {
            if (s[i] != 'F')
                printf("%c", s[i]);
        }
        printf("\n");
    return 0;
}