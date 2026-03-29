#include <stdio.h>
#include <string.h>

#define MOD 998244353
#define MAX_DIGITS 1000005

char n_str[MAX_DIGITS];
int digits[MAX_DIGITS];
int len;
int dp[MAX_DIGITS][2];

int dfs(int pos, int limit) {
    if (pos == len) {
        return 1; // 成功构造一个合法数字
    }
    if (dp[pos][limit] != -1) {
        return dp[pos][limit];
    }
    
    int res = 0;
    int upper = limit ? digits[pos] : 9;
    
    for (int d = 0; d <= upper; d++) {
        if (d == 5) continue; // 跳过数字5
        
        int new_limit = limit && (d == upper);
        res = (res + dfs(pos + 1, new_limit)) % MOD;
    }
    
    return dp[pos][limit] = res;
}

int main() {
    // 读取输入
    scanf("%s", n_str);
    len = strlen(n_str);
    
    // 将字符串转换为数字数组
    for (int i = 0; i < len; i++) {
        digits[i] = n_str[i] - '0';
    }
    
    // 初始化DP数组
    memset(dp, -1, sizeof(dp));
    
    // 计算结果
    int result = dfs(0, 1);
    printf("%d\n", result);
    
    return 0;
}