#include <stdio.h>
#include <stdlib.h>

#define MOD 993244853
#define MAXN 3000005
typedef long long ll;
int cnt[MAXN];

int main() {
    int n,a;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a);
        cnt[a]++;
    }
    ll ans = 1;
    int crt = 0;
    // 从后往前
    for (int i = n; i >= 1; i--) {
        // 增加时间限制等于i的菜肴数量
        crt += cnt[i];
        if (crt <= 0) {
            ans = 0;
            break;
        }
        // 乘法原理：当前时间槽有crt种选择
        ans = (ans * crt) % MOD;
        crt--; // 用掉一个选择
    }
    printf("%lld\n", ans);
    return 0;
}
