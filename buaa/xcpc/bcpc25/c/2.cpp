#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
ll k,n,sum,t;
vector<ll> a;
vector<int> ans;
vector<ll> others;
vector<ll> re;

bool dfs(int pos, ll cur_sum, ll L, ll R) {
    if (cur_sum >= L && cur_sum <= R) return 1;
    if (pos == others.size()) return 0;
    if (cur_sum > R) return 0;
    if (cur_sum + re[pos] < L) return 0;
    if (dfs(pos + 1, cur_sum, L, R)) return 1;
    ll new_sum = cur_sum + others[pos];
    if (dfs(pos + 1, new_sum, L, R)) return 1;
    return 0;
}

bool can_cover(int i, ll ai) {
    if (ai >= t) return 1;
    others.clear();
    for (int j = 0; j < n; ++j) {
        if (j != i) others.push_back(a[j]);
    }
    sort(others.rbegin(), others.rend());
    re.resize(others.size());
    if (!others.empty()) {
        re[others.size() - 1] = others.back();
        for (int j = (int)others.size() - 2; j >= 0; --j) {
            re[j] = re[j + 1] + others[j];
        }
    }
    
    ll L = t - ai;
    ll R = t - 1;
    return dfs(0, 0LL, L, R);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    
    cin >> n >> k;
    a.resize(n);
    sum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum += a[i];
    }
    
    if (sum == 0) {
        cout << "\n";
        return 0;
    }
    
    t = ((k - 1) % sum) + 1;
    
    for (int i = 0; i < n; ++i) {
        if (can_cover(i, a[i])) {
            ans.push_back(i + 1);
        }
    }
    
    if (ans.empty()) {
        cout << "\n";
    } else {
        for (size_t j = 0; j < ans.size(); ++j) {
            if (j > 0) cout << " ";
            cout << ans[j];
        }
        cout << "\n";
    }
    
    return 0;
}