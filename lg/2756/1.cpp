#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned ll;
using P = pair<ll, ll>;
#define int ll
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

const int N = 1e2 + 5;

/* 定义全局变量 */
struct Edge
{
    int to;
    ll cap;
    int rev; // 反向边在adj中的下标
};

vector<Edge> adj[N];
int level[N], iter[N]; // 当前弧优化

void add(int u, int v, ll cap)
{
    adj[u].push_back({v, cap, (int)adj[v].size()});
    adj[v].push_back({u, 0, (int)adj[u].size() - 1});
}

bool bfs(int s, int t)
{
    memset(level, -1, sizeof(level));
    queue<int> q;
    level[s] = 0;
    q.push(s);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (auto &e : adj[u])
        {
            if (e.cap > 0 && level[e.to] < 0)
            {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
    }
    return level[t] != -1;
}

ll dfs(int u, int t, ll f)
{
    if (u == t)
        return f; // 回溯值保证相同且线性更新
    // 注意i是引用
    for (int &i = iter[u]; i < adj[u].size(); ++i)
    {
        Edge &e = adj[u][i], &re = adj[e.to][e.rev];
        if (e.cap > 0 && level[u] < level[e.to])
        {
            ll d = dfs(e.to, t, min(f, e.cap));
            if (d)
            {
                e.cap -= d, re.cap += d;
                return d;
            }
        }
    }
    return 0;
}

ll dinic(int s, int t)
{
    ll flow = 0;
    while (bfs(s, t))
    {
        memset(iter, 0, sizeof(iter));
        flow += dfs(s, t, INF);
    }
    return flow;
}
void solve()
{
    int m, n;
    cin >> m >> n;

    F(m)
    add(0, i, 1);
    F3(i, m + 1, n)
    add(i, n + 1, 1);

    // 0 外1~m 英m+1~n n+1
    int u = 0, v = 0;
    while ((cin >> u >> v) && u != -1)
        add(u, v, 1);
    cout << dinic(0, n + 1) << endl;
    F3(i, 1, m)
    {
        for (auto &e : adj[i])
        {
            if (e.to && !e.cap)
            {
                cout << i << ' ' << e.to << endl;
                break;
            }
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}