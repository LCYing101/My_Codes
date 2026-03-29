#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
typedef long long ll;
void simple_sieve(int limit, int is_prime[])
{
    memset(is_prime, 1, (limit + 1) * sizeof(int));
    is_prime[0] = is_prime[1] = 0;
    for (int p = 2; p * p <= limit; p++)
    {
        if (is_prime[p])
        {
            for (int i = p * p; i <= limit; i += p)
            {
                is_prime[i] = 0;
            }
        }
    }
}
ll sieve_count(ll n)
{
    if (n < 2)
        return 0;

    int limit = (int)sqrt(n) + 1;
    int *is_prime_small = (int *)malloc((limit + 1) * sizeof(int));
    simple_sieve(limit, is_prime_small);

    // 计算小范围内的质数个数
    ll count = 0;
    for (int i = 2; i <= limit; i++)
    {
        if (is_prime_small[i])
            count++;
    }

    int segment_size = 100000; // 分段大小，可根据内存调整
    int *is_prime = (int *)malloc(segment_size * sizeof(int));

    for (ll low = limit + 1; low <= n; low += segment_size)
    {
        ll high = low + segment_size - 1;
        if (high > n)
            high = n;

        memset(is_prime, 1, segment_size * sizeof(int));

        for (int p = 2; p <= limit; p++)
        {
            if (is_prime_small[p])
            {
                ll start = (low / p) * p;
                if (start < low)
                    start += p;

                for (ll j = start; j <= high; j += p)
                {
                    is_prime[j - low] = 0;
                }
            }
        }

        for (ll i = low; i <= high; i++)
        {
            if (is_prime[i - low])
            {
                count++;
            }
        }
    }
    free(is_prime_small);
    free(is_prime);
    return count;
}

int main()
{
    ll n;
    scanf("%lld", &n);
    ll count = sieve_count(n);
    printf("%lld\n", count + 1);

    return 0;
}