#include <stdio.h>
#include <string.h>
char s[1005], s0[1005];
int ans = 0;
int main()
{
    scanf("%s%s", &s, &s0);
    // printf("%s\n",s0);
    if (strlen(s0) < strlen(s))
    {
        printf("0\n");
        return 0;
    }
    for (int i = 1; i + strlen(s) - 1 <= strlen(s0); i++)
    {
        int cnt = 0;
        for (int j = 1; j <= strlen(s); j++)
        {
            if (s[j] != s0[i + j - 1])
                cnt++;
        }
        if (cnt <= 3)
            ans++;
    }
    printf("%d\n",ans);
    return 0;
}