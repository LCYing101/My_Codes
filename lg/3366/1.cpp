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
const int maxn = 5e3 + 5, maxe = 2e5 + 5;
/* 定义全局变量 */
void solve()
{
    //关键数组：dis[] , vis[] 记录 各点距离连通图的距离 , 已访问的点
    int n, m, dis[maxn], crt = 1;
    ll ans = 0;
    bool vis[maxn];
    memset(vis, 0, sizeof(vis));
    cin >> n >> m;
    vector<vector<P>> a(n + 5);
    int x, y, z;
    F(m)
    {
        cin >> x >> y >> z;
        a[x].emplace_back(make_pair(y, z)), a[y].emplace_back(make_pair(x, z));
    }

    dis[1] = 0;
    F3(i, 2, n) dis[i] = INF;

    int cnt = 0;
    while (++cnt < n) //加n-1个点
    {
        for (auto i : a[crt])
        {
            int to = i.first, w = i.second;
            if (!vis[to] && w < dis[to])
                dis[to] = w;
        }
        vis[crt] = 1;

        int _min = INF;
        F3(i, 1, n)
        {
            if (!vis[i] && dis[i] < _min)
            {
                _min = dis[i], crt = i;
            }
        }

        if (_min == INF)
        {
            cout << "orz" << endl;
            return;
        }
        ans += _min;
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}