#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 100 + 5;
int n;
string s, t;
bool dp[maxn][maxn];
bool dif[maxn];
/* 定义全局变量 */
void solve()
{
    vector<P> ans;
    cin >> n >> s >> t;
    F3(i, 0, n)
    dp[i][i] = 1;
    F3(len, 1, n - 1)
    {
        F3(i, 0, n - len - 1)
        {
            // i ~ i+len
            if (s[i] == s[i + len] && (dp[i + 1][i + len - 1] || len == 1))
                dp[i][i + len] = 1;
        }
    }
    F3(i, 0, n - 1)
    dif[i] = (s[i] != t[i]);
    int p1 = 0;
    while (p1 < n)
    {
        if (!dif[p1])
        {
            p1++;
            continue;
        }
        int p2 = p1 + 1;
        while (p2 < n && !dp[p1][p2])
            p2++;
        if (p2 == n)
        {
            cout << -1 << endl;
            return;
        }
        F3(i, p1, p2)
        dif[i] = !dif[i];
        ans.emplace_back(make_pair(p1, p2));
        p1++;
    }
    cout << ans.size() << endl;
    for (auto i : ans)
    {
        cout << i.first << ' ' << i.second << endl;
    }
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