#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

void solve() {
    unsigned long long a;
    int n;
    cin >> a >> n;
    vector<int> d(n);
    for (int i = 0; i < n; ++i) {
        cin >> d[i];
    }

    string s = to_string(a);
    int L = s.length();

    vector<unsigned long long> cands;

    char min_d = d[0] + '0';
    char max_d = d.back() + '0';

    // Candidate 1: Length L - 1 (Maximized)
    if (L > 1) {
        string cand(L - 1, max_d);
        cands.push_back(stoull(cand));
    }

    // Candidate 2: Length L + 1 (Minimized)
    char first_nz = '0' - 1;
    for (int x : d) {
        if (x > 0) {
            first_nz = x + '0';
            break;
        }
    }
    
    if (first_nz >= '0') {
        string cand = string(1, first_nz) + string(L, min_d);
        cands.push_back(stoull(cand));
    } else {
        // If '0' is the only available digit in D
        cands.push_back(0); 
    }

    // Candidates 3: Length L (Branching)
    string pref = "";
    bool match = true;
    for (int i = 0; i < L; ++i) {
        int current_digit = s[i] - '0';
        
        // Branch A: Branch lower, maximize the rest
        int best_less = -1;
        for (int x : d) {
            if (x < current_digit) best_less = x;
        }
        if (best_less != -1) {
            string cand = pref + to_string(best_less);
            cand += string(L - 1 - i, max_d);
            cands.push_back(stoull(cand));
        }
        
        // Branch B: Branch higher, minimize the rest
        int best_greater = -1;
        for (int x : d) {
            if (x > current_digit) {
                best_greater = x;
                break;
            }
        }
        if (best_greater != -1) {
            string cand = pref + to_string(best_greater);
            cand += string(L - 1 - i, min_d);
            cands.push_back(stoull(cand));
        }
        
        // Try to keep matching exactly
        bool found_curr = false;
        for (int x : d) {
            if (x == current_digit) found_curr = true;
        }
        
        if (found_curr) {
            pref += to_string(current_digit);
        } else {
            match = false; // Cannot continue perfect prefix matching
            break;
        }
    }
    
    // If we matched every digit exactly, 'a' itself is valid
    if (match) {
        cands.push_back(stoull(pref));
    }

    // Find the minimum absolute difference
    unsigned long long min_diff = -1; // Resolves to maximum possible unsigned long long
    for (unsigned long long c : cands) {
        unsigned long long diff = (a > c) ? (a - c) : (c - a);
        if (diff < min_diff) {
            min_diff = diff;
        }
    }

    cout << min_diff << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}