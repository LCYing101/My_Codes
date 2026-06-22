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
    VI a(n + 1), pre_abs(n + 1), pre(n + 1);
    F(n) cin >> a[i], pre_abs[i] = pre_abs[i - 1] + abs(a[i]), pre[i] = pre[i - 1] + a[i];
    int max_val = pre[n], max_idx = -1;
    F3(i, 1, n)
    {
        if (a[i] > 0)
        {
            int curr_val = pre_abs[i - 1] - a[i] + pre[n] - pre[i];
            if (curr_val > max_val)
                max_val = curr_val, max_idx = i;
        }
    }
    if (max_idx == -1)
    {
        cout << 0 << endl
             << endl;
        return;
    }
    VI ans;
    int cnt = 0;
    rof(i, max_idx - 1, 1)
    {
        if ((a[i] > 0 && cnt % 2 == 0) || (a[i] < 0 && cnt % 2))
        {
            ans.emplace_back(i);
            cnt++;
        }
    }
    ans.emplace_back(max_idx);
    cout << ans.size()<<endl;
    for(auto &i : ans)
    cout << i << ' ';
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