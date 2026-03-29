#include <stdio.h>
#define Mod 998244353
typedef long long ll;
int n;
ll a[200005], ans = 0, pre[200005],pow3[200005];
// ll quick_power(ll base, ll power, ll p)
// {
//     ll result = 1;
//     base = base % p;
//     while (power > 0)
//     {
//         if (power & 1)
//         {
//             result = (result * base) % p;
//         }
//         base = (base * base) % p;
//         power >>= 1;
//     }
//     return result;
// }
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld", &a[i]);
    }
    pre[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        pre[i] = pre[i - 1] * a[i] % Mod;
    }
    pow3[0]=1;
    for(int i=1;i<=n;i++){
        pow3[i]=pow3[i-1]*3%Mod;
    }
    if (n == 1)
    {
        printf("%lld\n", a[1]);
        return 0;
    }
    for (int i = 1; i <= n - 1; i++)
    {
        ll temp = pre[i];
        temp = (temp * 2 % Mod) * pow3[n-1-i] % Mod;
        ans = (ans + temp) % Mod;
    }
    ans = (ans + pre[n]) % Mod;
    printf("%lld\n", ans);
    return 0;
}