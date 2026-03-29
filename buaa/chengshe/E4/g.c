#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll a[105];
void solve()
{
    ll n, k, flag = 1, sum = 1;
    scanf("%lld%lld", &n, &k);
    F(n)
    {
        scanf("%lld", &a[i]);
        if (a[i] == 0)
            sum = 0;
        else if (a[i] < 0)
            flag = -flag, a[i] = -a[i];
    }
    F(n)
    {
        sum *= a[i];
        if(sum>(int)1e6){
            if(flag == 1) printf(">\n");
            else printf("<\n");
            break;
        }
        if(i == n){
            sum*=flag;
            if(sum<k)printf("<\n");
            else if(sum>k)printf(">\n");
            else if(sum == k)printf("=\n");
        }
    }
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