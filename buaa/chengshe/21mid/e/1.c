#include <stdio.h>
struct s
{
    int xh;
    double sco;
} s[310];
int cmp(struct s x, struct s y)
{
    if (x.sco < y.sco)
        return 1;
    else if (x.sco == y.sco && x.xh < y.xh)
        return 1;
    return 0;
}
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d%lf", &s[i].xh, &s[i].sco);
        // printf("%lf %d\n",s[i].sco,s[i].xh);
    }
    int flag = 1;
    while (flag)
    {
        flag = 0;
        for (int i = 1; i < n; i++)
        {
            if (!cmp(s[i], s[i + 1]))
            {
                struct s temp;
                temp = s[i];
                s[i] = s[i + 1];
                s[i + 1] = temp;
                flag = 1;
            }
        }
    }
    for(int i=1;i<=n;i++){
        printf("%08d %.2lf\n",s[i].xh,s[i].sco);
    }
    return 0;
}