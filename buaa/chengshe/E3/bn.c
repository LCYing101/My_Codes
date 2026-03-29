#include <stdio.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn 5000005
int n, dp[2][60];
int main()
{
    scanf("%d", &n);
    if (n % 2)
    {
        int t, ans = 0;
        while (n--)
        {
            scanf("%d", &t);
            ans ^= t;
        }
        printf("%d\n", ans);
    }
    else
    {
        int t = 0, temp, _temp;
        F(n)
        {
            scanf("%d", &temp);
            t ^= temp;
            _temp = temp;
            int ii = 0;
            while (ii<=30)
            {
                if (_temp & 1)
                    dp[1][ii++] ^= temp;
                else
                    dp[0][ii++] ^= temp;
                _temp >>= 1;
            }
        }
        int ii = 0;
        while (t ^ 1)
            t >>= 1, ii++; //(1<<i)
        int ans1 = dp[1][ii], ans2 = dp[0][ii];
        if (ans1 > ans2)
            ans1 = ans1 ^ ans2, ans2 = ans1 ^ ans2, ans1 = ans1 ^ ans2;
        printf("%d %d\n", ans1, ans2);
    }
    return 0;
}