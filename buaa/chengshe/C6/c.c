#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int flag[105];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    int cnt = 1;
    F3(i, 1, n)
    {
        int num = 1; // 已经报数
        while (num < m)
        {
            if (!flag[cnt]) // 合法
            {
                ++num;
                ++cnt;
            }
            else
            {
                ++cnt;
            }
            if (cnt == n + 1)
                cnt = 1;
        }
        while (flag[cnt])
        {
            cnt++;
            if (cnt == n + 1)
                cnt = 1;
        }
        flag[cnt] = 1;
        printf("%d ", cnt);
    }
    printf("\n");
    return 0;
}