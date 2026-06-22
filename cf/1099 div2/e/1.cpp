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
#define F(n) F3(i, 1, n)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

const int MAXN = 2005;
int f[MAXN][MAXN];
int H_arr[MAXN][MAXN];
int pref_H[MAXN][MAXN];
int up[MAXN][12];
int depth[MAXN];
vector<int> adj[MAXN];
int n, d;

int get_f(int x, int k)
{
    if (k < 0 || k > n)
        return 0;
    return f[x][k];
}

void dfs(int u, int p, int dep)
{
    depth[u] = dep;
    up[u][0] = p;
    for (int i = 1; i < 12; ++i)
    {
        up[u][i] = up[up[u][i - 1]][i - 1];
    }
    // 计算前缀和
    for (int k = 0; k <= n; ++k)
    {
        pref_H[u][k] = pref_H[p][k] + H_arr[u][k];
    }
    for (int v : adj[u])
    {
        if (v != p)
        {
            dfs(v, u, dep + 1);
        }
    }
}

int get_lca(int u, int v)
{
    if (depth[u] < depth[v])
        swap(u, v);
    for (int i = 11; i >= 0; --i)
    {
        if (depth[u] - (1 << i) >= depth[v])
            u = up[u][i];
    }
    if (u == v)
        return u;
    for (int i = 11; i >= 0; --i)
    {
        if (up[u][i] != up[v][i])
        {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}
void get_parent(int u, int p)
{
    up[u][0] = p;
    for (auto &i : adj[u])
    {
        if (i == p)
            continue;
        get_parent(i, u);
    }
}
void solve()
{
    cin >> n >> d;
    F3(i, 1, n)
    {
        adj[i].clear();
    }
    int u, v;
    F(n - 1)
    {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    F3(i, 1, n)
    {
        F3(j, 0, n)
        f[i][j] = 0;
        queue<int> q;
        VI dis(n + 1, -1);
        q.push(i);
        dis[i] = 0;
        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            f[i][dis[curr]]++;
            for (int nxt : adj[curr])
            {
                if (dis[nxt] == -1)
                {
                    dis[nxt] = dis[curr] + 1;
                    q.push(nxt);
                }
            }
        }
    }

    // 为了后面
    get_parent(1, 0);

    F3(i, 2, n)
    {
        int p = up[i][0];
        VI C_down(n + 1, 0), C_up(n + 1, 0);

        queue<int> q;
        VI dis(n + 1, -1);

        // C_down: 从 i 出发，严格不经过 p
        q.push(i);
        dis[i] = 0;
        dis[p] = -2;
        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            C_down[dis[curr]]++;
            for (int nxt : adj[curr])
            {
                if (dis[nxt] == -1)
                {
                    dis[nxt] = dis[curr] + 1;
                    q.push(nxt);
                }
            }
        }

        // C_up: 从 p 出发，严格不经过 i
        fill(dis.begin(), dis.end(), -1);
        q.push(p);
        dis[p] = 0;
        dis[i] = -2;
        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            C_up[dis[curr]]++;
            for (int nxt : adj[curr])
            {
                if (dis[nxt] == -1)
                {
                    dis[nxt] = dis[curr] + 1;
                    q.push(nxt);
                }
            }
        }

        for (int k = 0; k <= n; ++k)
        {
            int E = 0;
            if (k > 0)
                E = C_down[k - 1] + C_up[k - 1];
            H_arr[i][k] = f[i][k] - E; // debug
        }
    }
    for (int k = 0; k <= n; ++k)
        H_arr[1][k] = f[1][k];

    for (int k = 0; k <= n; ++k)
        pref_H[0][k] = 0;
    depth[0] = 0;
    for (int i = 0; i < 12; ++i)
        up[0][i] = 0;

    dfs(1, 0, 1);

    int ans = 0;
    F3(u, 1, n)
    {
        F3(v, u + 1, n)
        {
            int lca = get_lca(u, v);
            int L = depth[u] + depth[v] - 2 * depth[lca] + 1;
            int delta = d - L;
            if (delta < 0)
                continue;
            if (!delta)
            {
                ans += L - 2;
                continue;
            }
            int S = pref_H[u][delta] + pref_H[v][delta] - 2 * pref_H[lca][delta] + f[lca][delta];
            ans += S;
        }
    }
    cout << ans / 3 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
        solve();
    return 0;
}