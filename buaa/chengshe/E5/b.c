#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int qpow(int a, long long b, int p)
{
    int ans = 1;
    int base = a;
    while (b > 0)
    {
        if (b & 1)
        {
            ans = ans * (long long)base % p;
        }
        base = (long long)base * base % p;
        b >>= 1;
    }
    return ans;
}
int main()
{
    int tt;
    scanf("%d",&tt);
    while(tt--) {
        int a,p;
        ll b;
        scanf("%d%lld%d",&a,&b,&p);
        printf("%d\n",qpow(a,b,p));
    }
    return 0;
}