#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// 辅助函数：计算一个整数的各位数字之和
int sum_of_digits(int n) {
    int s = 0;
    while (n > 0) {
        s += n % 10;
        n /= 10;
    }
    return s;
}

void solve() {
    string s;
    cin >> s;
    
    // 长度为1直接输出，这是x <= 9的情况
    if (s.length() == 1) {
        cout << s << "\n";
        return;
    }

    int tot = 0;
    vector<int> orig_count(10, 0);
    for (char c : s) {
        orig_count[c - '0']++;
        tot += (c - '0');
    }

    // A2 的范围必然落在 [tot - 200, tot] 内
    int start_A2 = max(1, tot - 200);
    for (int A2 = start_A2; A2 <= tot; ++A2) {
        int curr = A2;
        vector<int> seq;
        seq.push_back(curr);
        
        // 推演 A3, A4... 直到个位数
        while (curr > 9) {
            curr = sum_of_digits(curr);
            seq.push_back(curr);
        }
        
        // 验证等式: tot == A2 + A3 + ... + Ak + Ak
        int sum_eq = 0;
        for (int x : seq) {
            sum_eq += x;
        }
        sum_eq += seq.back(); 

        if (sum_eq == tot) {
            // 验证可用字符集: 当前序列的数字拆成字符是否是总字符的子集
            vector<int> count(10, 0);
            for (int x : seq) {
                string sx = to_string(x);
                for (char c : sx) {
                    count[c - '0']++;
                }
            }

            bool ok = true;
            for (int i = 0; i < 10; ++i) {
                if (count[i] > orig_count[i]) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                // 找到合法的序列了！现在分配剩余字符给 A1
                vector<int> rem_count = orig_count;
                for (int i = 0; i < 10; ++i) {
                    rem_count[i] -= count[i];
                }

                string A1 = "";
                // A1 不能有前导零，先挑一个非零数字放在开头
                for (int i = 1; i < 10; ++i) {
                    if (rem_count[i] > 0) {
                        A1 += to_string(i);
                        rem_count[i]--;
                        break;
                    }
                }
                
                // 将所有剩下的数字全部塞进 A1 里（因为只要位数不变，任意排列得到的数字和都等于A2）
                for (int i = 0; i < 10; ++i) {
                    while (rem_count[i] > 0) {
                        A1 += to_string(i);
                        rem_count[i]--;
                    }
                }

                // 按顺序拼接 A1, A2, A3... 输出
                string res = A1;
                for (int x : seq) {
                    res += to_string(x);
                }
                cout << res << "\n";
                return;
            }
        }
    }
}

int main() {
    // 提升 cin/cout 速度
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