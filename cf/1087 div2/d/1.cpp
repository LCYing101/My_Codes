#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int r, g, b;
    cin >> r >> g >> b;
    int cnt[3] = {r, g, b};
    char ch[3] = {'R', 'G', 'B'};
    string ans;
    while (true)
    {
        int num = -1, _max = -1,n = ans.size();
        bool flag = false;
        for (int c = 0; c < 3; ++c)
        {
            if (cnt[c] == 0 || n && ans[n - 1] == ch[c] || n >= 3 && ans[n - 3] == ch[c])
                continue;
            if (cnt[c] > _max || (cnt[c] == _max && n >= 2 && ch[c] == ans[n - 2]))
                _max = cnt[c], num = c, flag = true;
        }
        if (!flag)
            break;
        ans += ch[num];
        cnt[num]--;
    }
    cout << ans << endl;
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