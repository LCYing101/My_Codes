#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<P>> mp(n + 1);
    int v, u, w;
    F(m)
    {
        cin >> v >> u >> w;
        mp[v].emplace_back(mkp(u, w)), mp[u].emplace_back(mkp(v, w));
    }
    F(n) cin >> a[i];

    int ans;
    F3(i, 1, n)
    {
        ans = a[i];//留在本地
        for (auto &[to,w] : mp[i]){
            ans = min(ans,a[to] + 2*w);
        }
        cout << ans << ' ';
    }
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}