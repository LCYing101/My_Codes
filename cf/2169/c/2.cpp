#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
ll maxArraySum(int n, vector<int>& a) {
    ll sum = 0;
    for (int num : a) {
        sum += num;
    }
    ll _max = 0;
    ll curr = 0;
    // 使用动态规划思想遍历所有可能的区间右端点
    for (int i = 0; i < n; i++) {
        int replace_value = (i + 1) * 2;
        // 重新开始一个区间（只包含当前元素）
        // 延续之前的区间（将当前元素加入现有区间）
        curr = max((replace_value - a[i]), 
                          curr + (i + 1) * 2 - a[i]);
        // 更新全局最大增益
        _max = max(_max, curr);
    }
    
    return sum + _max;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        
        cout << maxArraySum(n, a) << "\n";
    }
    return 0;
}