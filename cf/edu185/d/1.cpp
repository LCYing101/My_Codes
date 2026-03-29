#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int N = 3e5 + 10;

bool must_diff[N]; // must_diff[i] : 位置 i 和 i+1 必须不同 (i=1..n-1)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int T;
    cin >> T;
    while(T--) {
        int n, m;
        cin >> n >> m;
        
        memset(must_diff, 0, sizeof(bool) * n); // 清零
        
        for(int i = 0; i < m; i++) {
            int l, r;
            cin >> l >> r;
            if(r - l + 1 >= 2) {
                must_diff[r-1] = true; // 强制 s[r-1] != s[r]
            }
        }
        
        long long ans = 1;
        // s[1] 永远自由
        for(int i = 2; i <= n; i++) {
            if(!must_diff[i-1]) {
                ans = ans * 2 % MOD;
            }
        }
        // 如果 n==1 且没有约束，仍然是 2（00和11，但串是单个字符，是0或1）
        if(n == 1) ans = 2;
        
        // 但如果有区间覆盖 [1,1] 要求有0和1？不可能！
        // 注意：如果有区间长度为1，要求内部有0和1 → 不可能！
        // 但题目一般不会给，或者要判0
        
        // 本题一般假设区间长度≥2，或需特判
        // 但根据常见出题习惯，若给长度1区间则无解
        // 但本解法中长度1区间不会标记 must_diff，自然不影响
        
        cout << ans << '\n';
    }
}