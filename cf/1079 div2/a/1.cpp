#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 计算非负整数的数字和
ll digit_sum(ll n) {
    if (n == 0) return 0;
    ll sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    for (int t = 0; t < T; ++t) {
        ll x;
        cin >> x;
        
        int cnt = 0;
        // k 从 1 开始是为了排除 y=0（通常不把 0 视为正整数）
        for (int k = 1; k <= 300; ++k) {
            ll y = x + k;
            if (y <= 0) continue;                // y 必须非负
            if (digit_sum(y) == k) ++cnt;
        }
        cout << cnt << '\n';
    }
    return 0;
}