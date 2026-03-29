#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll ff[15], count;
int op, n;
long long f(int n, int cnt)
{
    // if (!op && cnt >= 1)
    //     cnt = 1; // when op = 0
    count++;
    F(cnt)
    printf("|   ");
    printf("calculate begin f(%d)\n", n);
    if (op && ff[n] != -1)
    {
        F(cnt)
        printf("|   ");
        printf("calculated before return f(%d) = %lld\n", n, ff[n]);
        return ff[n];
    }
    if (n == 3)
    {
        F(cnt)
        printf("|   ");
        ff[3] = 1;
        printf("calculate end return f(%d) = %lld\n", n, (ll)1);
        return 1;
    }
    long long fn = 0;
    for (int i = 3; i <= n; i++)
    {
        if (i == 3 || i == n)
        {
            fn += f(n - 1, cnt + 1);
        }
        else
        {
            fn += f(n - i + 2, cnt + 1) * f(i - 1, cnt + 1);
        }
    }
    F(cnt)
    printf("|   ");
    printf("calculate end return f(%d) = %lld\n", n, fn);
    return ff[n] = fn;
}
void solve()
{
    count = 0;
    memset(ff, -1, sizeof(ff));
    printf("answer f(%d) = %lld\n", n, f(n, 0));
    printf("total function invoked count = %lld\n", count);
}
int main()
{
    while (scanf("%d%d", &op, &n) != EOF)
        solve();
    return 0;
}