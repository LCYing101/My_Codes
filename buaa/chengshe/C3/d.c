#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int n, s[40];
    ll two[40];
    unsigned int a;
    two[0]=1;
    for(int i=1;i<=32;i++) two[i]=2*two[i-1];
    scanf("%d", &n);
    F(n)
    {
        unsigned int ans = 0;
        scanf("%u", &a);
        for (int i = 0; i < 32; i++)
        {
            s[i] = (a >> i) & 1;
            // printf("%d",s[i]);
            if (s[i])
                ans += two[31-i];
        }
        printf("%u\n", ans);
    }
    return 0;
}