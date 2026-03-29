#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

vector<int> manacher(string s)
{
    // 预处理字符串成奇数长(2n+3)
    string t = "^";
    for (char c : s)
        t += "#",t += c;
    t += "#$";

    int n = t.size();
    vector<int> p(n, 1);//p[i] 表示以 i 为中心的最长回文半径
    int mid = 0, r = 0; // mid 为当前最右回文串的中心，r 为其右边界
    for (int i = 1; i < n - 1; ++i)
    {
        // 利用对称性初始化 p[i]
        if (i < r)
            p[i] = min(p[2 * mid - i], r - i);//保证已知
        while (t[i + p[i]] == t[i - p[i]])
            p[i]++;
        // 更新右边界和中心
        if (i + p[i] > r)
            r = i + p[i] , mid = i;
    }
    return p;
}

int main()
{
    string s;
    while (cin >> s)
    {
        vector<int> p = manacher(s);
        int max_len = 0;
        for (int &x : p)
        {
            // 在预处理串中的半径 p[i] - 1 正好是原串中的回文长度
            max_len = max(max_len, x - 1);
        }
        cout << max_len << endl;
    }
    return 0;
}