#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include<stdint.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int hash_ll(long long key) {
    const uint64_t mul = 11400714819323198485ULL;
    uint64_t x = (uint64_t)key;
    x *= mul;
    return (int)(x >> 32);
}

int main()
{
    int n;
    scanf("%d",&n);
    while(n--){
        ll a;
        scanf("%lld",&a);
        printf("%d\n",hash_ll(a));
    }
    return 0;
}