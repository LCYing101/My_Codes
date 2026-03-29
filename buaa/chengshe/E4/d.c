#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll jc[25];
int main()
{
    jc[0] = 1, jc[1] = 1;
    F3(i, 2, 20)
    jc[i] = i * jc[i - 1];
    int N, M, n;
    scanf("%d%d%d", &N, &M, &n);
    F3(k, 0, n)
    {
        if (k > M || n-k > N-M)
        {
            printf("0.0000 ");
            continue;
        }
        double c1 = ((double)jc[M] / (double)jc[k]) / (double)jc[M - k],
               c2 = ((double)jc[N - M] /(double) jc[n - k]) / (double)jc[N - M - n + k],
               c3 = ((double)jc[N]/(double)jc[N-n])/(double)jc[n];
        double ans=c1*c2/c3;
        printf("%.4lf ",ans);
    }         
    printf("\n");
    return 0;
}