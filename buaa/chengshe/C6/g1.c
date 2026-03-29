#include <stdio.h>
#include <stdlib.h>
#define MOD 100003
int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    int* dp = (int*)malloc((N + 1) * sizeof(int));
    dp[0] = 1;
    long long sum = 1; 
    for (int i = 1; i <= N; i++) {
        dp[i] = sum % MOD;
        sum = (sum + dp[i]) % MOD;
        if (i >= K) {
            sum = (sum - dp[i - K] + MOD) % MOD;
        }
    }
    printf("%d\n", dp[N]);
    return 0;
}