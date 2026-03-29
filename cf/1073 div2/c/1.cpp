#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    for (int test = 0; test < t; ++test) {
        int n;
        string s;
        cin >> n >> s;
        
        int zeros = 0;
        for (char c : s) if (c == '0') ++zeros;
        
        vector<int> pos;
        for (int i = 0; i < n; ++i) {
            if ((i < zeros && s[i] == '1') || (i >= zeros && s[i] == '0')) {
                pos.push_back(i + 1);
            }
        }
        
        if (pos.empty()) {
            cout << "Bob\n";
        } else {
            cout << "Alice\n";
            cout << pos.size() << '\n';
            for (int p : pos) cout << p << ' ';
            cout << '\n';
        }
    }
    return 0;
}