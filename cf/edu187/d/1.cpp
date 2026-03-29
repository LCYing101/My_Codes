#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 2000020;
int timer[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    int cur_time = 0;
    for(int cas = 0; cas < t; cas++) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n);
        for(int &x : a) cin >> x;
        vector<int> b(m);
        for(int &x : b) cin >> x;
        int maxv = n + m;
        cur_time++;
        // unique a for marking and LCM
        vector<int> xs = a;
        sort(xs.begin(), xs.end());
        auto it = unique(xs.begin(), xs.end());
        xs.resize(it - xs.begin());
        // mark numbers divisible by at least one x in a (B_only candidates)
        for(int x : xs) {
            if(x == 0 || x > maxv) continue;
            for(ll j = x; j <= maxv; j += x) {
                timer[j] = cur_time;
            }
        }
        int B_only = 0;
        for(int y : b) {
            if(y > maxv || timer[y] != cur_time) B_only++;
        }
        // compute LCM of a
        ll L = 1;
        bool too_big = false;
        for(int val : xs) {
            if(too_big) break;
            ll x = val;
            if(x == 0) continue;
            ll g = __gcd(L, x);
            ll temp = L / g;
            if(temp > (ll)maxv / x) {
                too_big = true;
                continue;
            }
            L = temp * x;
            if(L > (ll)maxv) too_big = true;
        }
        int A_only = 0;
        if(!too_big && L >= 1 && L <= (ll)maxv) {
            for(int y : b) {
                if((ll)y % L == 0) A_only++;
            }
        }
        int C = m - A_only - B_only;
        if(A_only > B_only || (A_only == B_only && (C & 1))) {
            cout << "Alice\n";
        } else {
            cout << "Bob\n";
        }
    }
    return 0;
}