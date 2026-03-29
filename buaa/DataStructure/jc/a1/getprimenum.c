#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
bool is_prime(ll x)
{
    if (x == 1)
        return false;
    bool flag = 1;
    ll sq = sqrt(x);
    F3(i, 2, sq)
    {
        if (x % i == 0)
        {
            flag = 0;
            break;
        }
    }
    return flag;
}
ll reverse(ll x)
{
    ll tmp = 0;
    while (x)
    {
        tmp *= 10, tmp += x % 10, x /= 10;
    }
    return tmp;
}
void solve(ll x)
{
    // printf("x = %lld , rev = %lld\n",x,reverse(x));
    if (is_prime(x) && is_prime(reverse(x)))
        printf("yes\n");
    else
        printf("no\n");
}
int main()
{
    ll x;
    scanf("%lld",&x);
    solve(x);
    return 0;
}