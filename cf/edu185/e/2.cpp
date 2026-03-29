#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int N = 300010;

bool must_diff[N]; // must_diff[i] 表示第 i 和 i+1 位必须不同 (i=1..n-1)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        
        memset(must_diff, 0, sizeof(bool) * n);
        bool zero = false;
        
        for (int i = 0; i < m; ++i) {
            int l, r;
            cin >> l >> r;
            if (l == r) {           // 单个位置不可能既有0又有1
                zero = true;
            } else {
                must_diff[r - 1] = true;  // 强制 r-1 和 r 不同
            }
        }
        
        if (zero) {
            cout << "0\n";
            continue;
        }
        
        long long ans = 2;  // 第1位有2种选择
        for (int i = 2; i <= n; ++i) {
            if (!must_diff[i - 1]) {
                ans = ans * 2 % MOD;
            }
            // else 只能1种，不乘
        }
        
        cout << ans << "\n";
    }
    return 0;
}