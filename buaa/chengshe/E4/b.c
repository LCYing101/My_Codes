#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int map[1005][1005];
int main()
{
    int n, k;
    scanf("%d%d", &n, &k);
    F3(i, 1, n)
    {
        F3(j, 1, n)
        {
            if ((i + j) % 2 == 0)
                F3(ii, 1 + (i - 1) * k, i * k)
            F3(jj, 1 + (j - 1) * k, j * k)
            map[ii][jj] = 1;
        }
    }
    F3(i, 1, n * k)
    {
        F3(j, 1, n * k)
        {
            if (map[i][j])
                printf("1");
            else
                printf(" ");
        }
        printf("\n");
    }
    return 0;
}