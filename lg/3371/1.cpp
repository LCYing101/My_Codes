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
// #define int long long
///////////////////////
const int maxn = 2e5 + 5;
int n, m, s, dis[maxn];
bool vis[maxn];
/* 定义全局变量 */

void solve()
{
    // init
    cin >> n >> m >> s;
    vector<vector<P>> a(n + 1); //1编号 2距离
    F(n)
    dis[i] = INF;
    int u, v, w;
    F(m)
    cin >> u >> v >> w, a[u].emplace_back(make_pair(v, w));
    // work
    priority_queue<P, vector<P>, greater<P>> q; // 1距离 2编号
    dis[s] = 0;
    q.push(make_pair(dis[s], s));
    while (!q.empty())
    {
        int from = q.top().second;
        q.pop();
        if (vis[from])
            continue;
        vis[from] = 1;
        //每次更新就确定一个点
        for (auto i : a[from])
        {
            int to = i.first,w = i.second;
            if (vis[to])
                continue;
            if (dis[to] > dis[from] + w)
            {
                dis[to] = dis[from] + w;
                q.push(make_pair(dis[to], to));
            }
        }
    }
    // output
    F(n) cout << (dis[i] == INF ? ((1LL<<31)-1LL) : dis[i]) << ' ';
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}