#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9 + 5;
const int MAX_H = 200010;  // 高度最大可能值（n/2 + 10 左右就够）

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        vector<int> bal(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            bal[i] = bal[i - 1] + (s[i - 1] == '(' ? 1 : -1);
        }

        // min_pos[h] = 在后缀中，第一次达到高度 h 的最早位置（从左往右数）
        vector<int> min_pos(MAX_H, INF);
        int ans_d = INF;  // 我们希望找到最小的 d = p - k

        // 从右往左扫描
        for (int k = n; k >= 1; --k) {
            // 情况1：尝试把位置 k 的 ')' 换成 '('，即找一个后面高度比当前低1的位置
            if (s[k - 1] == ')') {
                int target = bal[k - 1] + 1;  // 需要后面有个位置高度 = 当前前缀+1
                if (target >= 0 && target < MAX_H) {
                    int p = min_pos[target];
                    if (p <= n && p > k) {
                        // 找到了！说明可以把 k 位置的 ) 改成 (，后面用 p 位置补上
                        int d = p - k;
                        ans_d = min(ans_d, d);
                    }
                }
            }

            // 情况2：记录当前位置 k 作为可能的交换点（高度 bal[k]）
            if (s[k - 1] == '(') {
                int h = bal[k];
                if (h >= 0 && h < MAX_H) {
                    min_pos[h] = min(min_pos[h], k);
                }
            }
        }

        if (ans_d == INF) {
            cout << "-1\n";
        } else {
            cout << n - ans_d << '\n';
        }
    }

    return 0;
}