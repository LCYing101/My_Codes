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
int pi[maxn];
/* 定义全局变量 */
int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1, s2;
    cin >> s1 >> s2;
    string s = s2 + "#" + s1;
    F3(i, 1, s.size() - 1)
    {
        int len = pi[i - 1];
        while (len != 0 && s[i] != s[len])
            len = pi[len - 1];
        if (s[i] == s[len])
            pi[i] = len + 1;
    }
    F3(i, s2.size() + 1, s.size() - 1)
    {
        if (pi[i] == s2.size())
            cout << i - 2 * s2.size() + 1 << endl;
    }
    F3(i, 0, s2.size() - 1)
        cout << pi[i] << " ";
    // cout << pi[i] << " ";
    cout << endl;
    return 0;
}