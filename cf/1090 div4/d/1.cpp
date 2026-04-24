#include <iostream>
#include <vector>

using namespace std;

const int MAX_PRIME = 200000; // 足够覆盖前 10001 个素数
vector<long long> primes;
bool is_prime[MAX_PRIME + 5];

// 线性筛 / 埃氏筛 预处理素数
void sieve() {
    fill(is_prime, is_prime + MAX_PRIME + 5, true);
    is_prime[0] = is_prime[1] = false;
    for (int p = 2; p * p <= MAX_PRIME; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= MAX_PRIME; i += p)
                is_prime[i] = false;
        }
    }
    for (int p = 2; p <= MAX_PRIME; p++) {
        if (is_prime[p]) primes.push_back(p);
    }
}

void solve() {
    int n;
    cin >> n;
    
    // 构造 a_i = p_i * p_{i+1}
    for (int i = 0; i < n; i++) {
        cout << primes[i] * primes[i + 1] << (i == n - 1 ? "" : " ");
    }
    cout << '\n';
}

int main() {
    // 优化 I/O
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    
    sieve(); // 预处理
    
    int tt;
    cin >> tt;
    while (tt--) {
        solve();
    }
    return 0;
}