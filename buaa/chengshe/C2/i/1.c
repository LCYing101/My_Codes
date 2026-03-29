#include <stdio.h>
int n, a[10005], t[10005];
int main()
{
    // int n, a[10005], t[10005];
    scanf("%d", &n);
    // printf("%d",n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a[i]);
        // printf("%d",a[i]);
        t[i] = -1;
    }
    t[a[1] + 1] = 1;
    for (int i = 2; i <= n; i++)
    {
        int cnt=0,crt=1;
        while(cnt<a[i]){
            if(t[crt] == -1) cnt++;
            crt++;
        }
        while(t[crt]!=-1) crt++;
        t[crt]=i;
    }
    for (int i = 1; i <= n; i++)
        printf("%d ", t[i]);
    printf("\n");
    return 0;
}