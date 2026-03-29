#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll dfs(int i, int j, int n)
{
    if (n == 1)
    {
        if (i == 1 && j == 1)
            return 1;
        if (i == 1 && j == 2)
            return 2;
        if (i == 2 && j == 1)
            return 3;
        return 4;
    }
    int bound = 1 << (n - 1);
    if (i <= bound && j <= bound)
        return dfs(i, j, n - 1);
    if (i <= bound && j > bound)
        return dfs(i, j - bound, n - 1) + (1 << (2*n-2));
    if (i > bound && j <= bound)
        return dfs(i - bound, j, n - 1) + 2 * (1 << (2*n-2));
    if (i > bound && j > bound)
        return dfs(i - bound, j - bound, n - 1) + 3 * (1 << (2*n-2));
}
int main()
{
    int n;
    scanf("%d", &n);
    F3(i, 1, 1 << n)
    {
        F3(j, 1, 1 << n)
        {
            printf("%lld ", dfs(i, j, n));
        }
        printf("\n");
    }
    return 0;
}