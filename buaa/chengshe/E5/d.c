#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll gcd(ll a, ll b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}
ll is_Prime(ll x)
{ // 是则返回1 不是返回最小因数
    ll s = sqrt(x);
    for (ll i = 2; i <= s; i++)
    {
        if (gcd(i, x) != 1)
            return i;
    }
    return 1;
}
int is_Pow(ll x)
{
    F3(i, 1, 63)
    if (x == ((ll)1 << (ll)i)) return 1;
    return 0;
}
void solve(ll x)
{
    int cnt = 0;
    while (is_Pow(x) == 0)
    {
        if(cnt>=60){
            printf("En taro\n");
            return;
        }
        cnt++;
        if (is_Prime(x) == 1)
            x |= (x << 1),x++;
        else x /= is_Prime(x);
    }
    printf("%lld %d\n",x,cnt);
}
int main()
{
    ll x;
    scanf("%lld", &x);
    solve(x);
    return 0;
}