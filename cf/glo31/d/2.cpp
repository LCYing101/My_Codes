#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        vector<long long> x(n);
        for (int i = 0; i < n; i++) {
            cin >> x[i];
        }
        
        if (n <= 1) {
            cout << 0 << "\n";
            continue;
        }
        
        // dp表示最大相切对数，maxR表示当前圆盘的最大可能半径
        int dp = 0;
        long long maxR = 0;  // 第一个圆盘半径为0（可以取任意值，0是最小值）
        
        for (int i = 1; i < n; i++) {
            long long dist = x[i] - x[i-1];
            
            // 情况1：不与前一个圆盘相切
            int dp_not_tangent = dp;
            long long maxR_not_tangent = dist - maxR;  // 最大可能半径
            
            // 情况2：与前一个圆盘相切
            int dp_tangent = -1;
            long long maxR_tangent = 0;
            
            // 相切需要满足：dist = maxR + r_i，且 r_i > 0
            long long r_i_if_tangent = dist - maxR;
            if (r_i_if_tangent > 0) {
                dp_tangent = dp + 1;
                maxR_tangent = r_i_if_tangent;
            }
            
            // 选择最优方案
            // 优先选择相切对数多的，如果相同则选择留下更大半径的
            if (dp_tangent > dp_not_tangent || 
                (dp_tangent == dp_not_tangent && maxR_tangent > maxR_not_tangent)) {
                dp = dp_tangent;
                maxR = maxR_tangent;
            } else {
                dp = dp_not_tangent;
                maxR = maxR_not_tangent;
            }
        }
        
        cout << dp << "\n";
    }
    
    return 0;
}
