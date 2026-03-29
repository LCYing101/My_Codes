#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> p(n), pos(n + 1);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        pos[p[i]] = i;
    }
    string x;
    cin >> x;
    
    vector<bool> need_cover(n, false);
    for (int i = 0; i < n; i++) {
        if (x[i] == '1') {
            need_cover[i] = true;
        }
    }
    
    vector<bool> covered(n, false);
    vector<pair<int, int>> operations;
    
    for (int op = 0; op < 5; op++) {
        int best_l = -1, best_r = -1;
        int best_count = 0;
        vector<bool> temp_covered = covered;
        
        for (int v = 1; v <= n; v++) {
            int i = pos[v];
            if (need_cover[i] && !covered[i]) {
                int l = i, r = i;
                int low_val = v, high_val = v;
                int count = 0;
                
                while (l > 0) {
                    int next_val = p[l - 1];
                    if (next_val < low_val) {
                        low_val = next_val;
                    } else if (next_val > high_val) {
                        high_val = next_val;
                    }
                    l--;
                    
                    for (int j = l; j <= r; j++) {
                        if (!temp_covered[j] && need_cover[j] && p[j] >= low_val && p[j] <= high_val) {
                            count++;
                            temp_covered[j] = true;
                        }
                    }
                }
                
                while (r < n - 1) {
                    r++;
                    int next_val = p[r];
                    if (next_val < low_val) {
                        low_val = next_val;
                    } else if (next_val > high_val) {
                        high_val = next_val;
                    }
                    
                    for (int j = l; j <= r; j++) {
                        if (!temp_covered[j] && need_cover[j] && p[j] >= low_val && p[j] <= high_val) {
                            count++;
                            temp_covered[j] = true;
                        }
                    }
                }
                
                if (count > best_count) {
                    best_count = count;
                    best_l = l;
                    best_r = r;
                }
            }
        }
        
        if (best_count == 0) break;
        
        operations.push_back({best_l, best_r});
        for (int i = best_l; i <= best_r; i++) {
            if (!covered[i] && need_cover[i] && p[i] >= min(p[best_l], p[best_r]) && p[i] <= max(p[best_l], p[best_r])) {
                covered[i] = true;
            }
        }
    }
    
    bool all_covered = true;
    for (int i = 0; i < n; i++) {
        if (need_cover[i] && !covered[i]) {
            all_covered = false;
            break;
        }
    }
    
    if (!all_covered) {
        cout << "-1\n";
    } else {
        cout << operations.size() << '\n';
        for (auto [l, r] : operations) {
            cout << l + 1 << ' ' << r + 1 << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}