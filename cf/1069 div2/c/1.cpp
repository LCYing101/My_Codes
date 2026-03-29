#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
int cnt[30], need[30];
/* 定义全局变量 */
void solve()
{
    string s, t;
    cin >> s >> t;
    F(26)
    cnt[i] = need[i] = 0;
    for (auto ch : s)
        need[ch - 'a' + 1]++;
    for (auto ch : t)
        cnt[ch - 'a' + 1]++;
    bool flag = 1;
    F3(i, 1, 26)
    if (cnt[i] < need[i])
        flag = 0;
    else
        cnt[i] -= need[i];
    if (!flag)
    {
        cout << "Impossible\n";
        return;
    }
    if (s.size() == t.size())
    {
        cout << s << endl;
        return;
    }
    int crt = 0;
    F3(i, 1, 26)
    {
        while (crt <= s.size() - 1 && s[crt] <= 'a' + i - 1)
            cout << s[crt++];
        F3(j, 1, cnt[i])
        cout << (char)('a' + i - 1);
    }
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}