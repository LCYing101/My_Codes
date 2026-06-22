#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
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
    int n;
    cin >> n;
    VI a;
    int cnt_1 = 0, cnt_2 = 0;
    int tmp;
    int ans = 0;
    F(n)
    {
        cin >> tmp;
        if (tmp == 0)
            ans++;
        else
        {
            a.emplace_back(tmp);
            if (tmp == 1)
                cnt_1++;
            else
                cnt_2++;
        }
    }
    if (cnt_1 <= cnt_2)
    {
        ans += min(cnt_1, cnt_2) + (cnt_2 - cnt_1) / 3;
    }
    else
    {
        ans += min(cnt_1,cnt_2) + (cnt_1 - cnt_2) / 3;
    }
    // 2 2 后跟 1 2 都能消掉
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