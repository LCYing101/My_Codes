#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 100003
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn 100005
ll dp[maxn], pre[maxn];
int main()
{
    int n, k;
    scanf("%d%d", &n, &k);
    dp[0] = 1,pre[0]=1;
    F3(i, 1, n)
    {
        if (i - k > 0)
            dp[i] = pre[i - 1] - pre[i - k - 1];
        else
            dp[i] = pre[i - 1];
        dp[i] %= MOD;
        pre[i] = (pre[i - 1] + dp[i]) % MOD;
    }
        printf("%lld\n", (dp[n]+MOD)%MOD);
    return 0;
}