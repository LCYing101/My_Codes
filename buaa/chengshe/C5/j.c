#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#define ll long long
void Sieve(ll n) {
    if (n < 2) {
        printf("1\n");
        return;
    }
    if (n == 2) {
        printf("2\n");
        return;
    }
    ll size = (n + 1) / 2;
    bool *prime = (bool *)malloc(size * sizeof(bool));
    memset(prime, true, size * sizeof(bool));
    ll count = 1;
    for (ll i = 1; i < size; i++) {
        ll num = 2 * i + 1; 
        if (num > n) break;
        
        if (prime[i]) {
            count++;
            if (count % 10 == 0) printf("\n");
            ll start = (num * num) / 2;
            for (ll j = start; j < size; j += num) {
                prime[j] = false;
            }
        }
    }
    
    printf("%lld\n", count+1);
    free(prime);
}

int main() {
ll n;
    scanf("%lld", &n);
    Sieve(n);
    return 0;
}