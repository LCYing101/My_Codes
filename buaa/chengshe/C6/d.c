#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
char ch[500];
ll num[500];
int main()
{
    int n;
    scanf("%d", &n);
    while (n--)
    {
        ll ans = 0;
        scanf("%s", ch);
        int i;
        for (i = 0; ch[i] != '\0'; i++)
        {
            if (ch[i] >= '0' && ch[i] <= '9')
                num[i] = ch[i] - '0';
            else
                num[i] = ch[i] - 'a' + 10;
        }
        ll len = --i; // 从0开始
        ll base = 1,p=num[len];
        for(int i=len-1;i>=0;i--){
            ans += num[i] * base;
            base*=p;
        }
        printf("%lld\n",ans);
    }
    return 0;
}