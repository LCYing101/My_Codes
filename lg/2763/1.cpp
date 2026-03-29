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

const int N = 2e3 + 5;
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
    int k, n, m = 0, tmp;
    cin >> k >> n;
    const int s = 0, t = n + k + 1;
    F3(i, n + 1, n + k)
    {
        cin >> tmp;
        m += tmp;
        add(i, t, tmp);
    }
    int p;
    F3(i,1,n){
        add(s,i,1);
        cin >> p;
        while(p--){
            cin >> tmp;
            add(i,n+tmp,1);
        }
    }
    if(dinic(s,t) != m){
        cout << "No Solution!\n";
        return;
    }
    F(k){
        cout << i << ": ";
        for(auto &e : adj[n+i]){
            if(e.to == t) continue;
            if(e.cap) cout << e.to << ' ';
        }
        cout << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}