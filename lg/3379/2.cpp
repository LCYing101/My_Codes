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
#define mid(l, r) (((l) + (r)) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 5e5 + 5;
bool vis[maxn];
VVI a(maxn);
VI ans(maxn);
struct query
{
    int to, id;
};
vector<vector<query>> q(maxn);
/* 定义全局变量 */
struct DisjointSetUnion
{
    int fa[2 * maxn]; // 两倍是给拓展域并查集用的
    int find(int a) { return fa[a] == a ? a : fa[a] = find(fa[a]); }
    void merge(int a, int b) { fa[find(a)] = find(b); }
    DisjointSetUnion()
    {
        F(2 * maxn - 10)
        fa[i] = i;
    }
} dsu;
void add2(int u, int v)
{
    a[u].emplace_back(v), a[v].emplace_back(u);
}
void tarjan(int u)
{
    vis[u] = 1;
    for (int v : a[u])
    {
        if (!vis[v])
        {
            tarjan(v);
            dsu.fa[v] = u;
        }
    }
    for (auto &que : q[u])
    {
        if (vis[que.to])
        {
            ans[que.id] = dsu.find(que.to);
        }
    }
}
void solve()
{
    int n, m, s;
    cin >> n >> m >> s;
    int uu, vv;
    F(n - 1)
    {
        cin >> uu >> vv;
        add2(uu, vv);
    }
    F(m)
    {
        cin >> uu >> vv;
        q[uu].push_back({vv, i});
        q[vv].push_back({uu, i});
    }
    tarjan(s);
    F(m)
    {
        cout << ans[i] << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}