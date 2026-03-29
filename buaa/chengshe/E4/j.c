#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ll long long
#define MAXN 1000005
#define F(n) for(int i=1;i<=n;i++)
int mu[MAXN];           // 莫比乌斯函数值
int primes[MAXN];       // 素数表
int primeCount;         // 素数个数
int isPrime[MAXN];      // 标记是否为素数
int cnt[MAXN];          // 记录每个数字的出现次数
int a[MAXN];
ll F[MAXN];      // F[d]: 能被d整除的数字个数

// 线性筛法计算莫比乌斯函数
void mobius_sieve() {
    F(MAXN-5) isPrime[i] = 1;
    mu[1] = 1;
    primeCount = 0;
    
    for (int i = 2; i < MAXN; i++) {
        if (isPrime[i]) {
            primes[primeCount++] = i;
            mu[i] = -1;
        }
        
        for (int j = 0; j < primeCount && i * primes[j] < MAXN; j++) {
            isPrime[i * primes[j]] = 0;
            
            if (i % primes[j] == 0) {
                mu[i * primes[j]] = 0;
                break;
            } else 
                mu[i * primes[j]] = -mu[i];
            
        }
    }
}
int main() {
    int n;
    scanf("%d", &n);
    memset(cnt, 0, sizeof(cnt));
    // 读取数据并统计每个数的出现次数
    int maxVal = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        cnt[a[i]]++;
        if (a[i] > maxVal) {
            maxVal = a[i];
        }
    }
    
    // 计算莫比乌斯函数
    mobius_sieve();
    
    // 计算F[i]: 有多少个数是i的倍数
    memset(F, 0, sizeof(F));
    for (int i = 1; i <= maxVal; i++) {
        for (int j = i; j <= maxVal; j += i) {
            F[i] += cnt[j];
        }
    }
    
    // 计算互质对数量
    ll ans = 0;
    for (int i = 1; i <= maxVal; i++) {
        if (mu[i] != 0) {
            ll count = F[i];
            // C(count, 2) = count * (count - 1) / 2
            ans += (ll)mu[i] * count * (count - 1) / 2;
        }
    }
    printf("%lld\n", ans);
    return 0;
}