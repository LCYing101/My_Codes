#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n;
ll a[100005];
void init()
{
    scanf("%d", &n);
    F(n)
    scanf("%lld", &a[i]);
}
void solve()
{
    init();
}
int main()
{
    int tt;
    scanf("%d", &tt);
    while (tt--)
    {
        solve();
    }
    return 0;
}