#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int r, c, f[105][105], dp[105][105];
void init()
{
    scanf("%d%d", &r, &c);
    F3(i, 1, r)
    F3(j, 1, c)
    {
        scanf("%d", &f[i][j]);
        dp[i][j] = 1;
    }
}
int dfs(int i, int j)
{
    if (dp[i][j] != 1)
        return dp[i][j];
    int temp = 1;
    if (i > 1 && f[i][j] > f[i - 1][j])
        temp = temp > dfs(i - 1, j) + 1 ? temp : dfs(i - 1, j) + 1;
    if (i < r && f[i][j] > f[i + 1][j])
        temp = temp > dfs(i + 1, j) + 1 ? temp : dfs(i + 1, j) + 1;
    if (j > 1 && f[i][j] > f[i][j - 1])
        temp = temp > dfs(i, j - 1) + 1 ? temp : dfs(i, j - 1) + 1;
    if (j < c && f[i][j] > f[i][j + 1])
        temp = temp > dfs(i, j + 1) + 1 ? temp : dfs(i, j + 1) + 1;
    return dp[i][j] = temp;
}
int main()
{
    init();
    int ans = 1;
    F3(i, 1, r)
    F3(j, 1, c)
    ans = ans > dfs(i, j) ? ans : dfs(i, j);
    printf("%d\n",ans);
    return 0;
}