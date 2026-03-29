#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll dp[20][5];
void solve()
{
    memset(dp, 0, sizeof(dp));
    int n, l, r;
    scanf("%d%d%d", &n, &l, &r);
    F3(i,l,r){dp[1][i%3]++;}
    F3(i, 2, n)
    F3(j, l, r)
    F3(k, 0, 2)
        dp[i][(j + k) % 3] += dp[i - 1][k];
        printf("%lld\n",dp[n][0]);
}
int main()
{
    int t;
    scanf("%d", &t);
    while (t--)
    {
        solve();
    }
    return 0;
}