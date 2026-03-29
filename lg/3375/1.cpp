#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
const int maxn = 2e6 + 5;
/* 定义全局变量 */
int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string main, pattern;
    cin >> main >> pattern;
    int n = main.size(), m = pattern.size();
    vector<int> pi(m), ans;
    for (int i = 1, len = 0; i < m; i++)
    {
        while (len && pattern[i] != pattern[len])
            len = pi[len - 1];
        if (pattern[i] == pattern[len])
            pi[i] = ++len;
    }
    for (int i = 0, len = 0; i < n; i++)
    {
        while (len && main[i] != pattern[len])
            len = pi[len - 1];
        if (main[i] == pattern[len])
            if (++len == m) //这里的位置从0开始
                ans.emplace_back(i - m + 1), len = pi[len - 1];
    }
    for (int i : ans)
        cout << i + 1 << endl;
    F3(i, 0, m - 1)
    cout << pi[i] << ' ';
    cout << endl;
    return 0;
}