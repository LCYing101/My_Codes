#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u,v) make_pair(u, v) z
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

const int maxn = 8005;

/* 定义全局变量 */
bitset<maxn> reach[maxn];
int sz[maxn];

struct Edge
{
    int u, v;
};
bool cmp(int a,int b){
    return sz[a] > sz[b];
}
void solve()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;
        reach[i].reset();
        for (int j = 0; j < n; j++)
        {
            if (s[j] == '1')
            {
                reach[i].set(j + 1);
            }
        }
        sz[i] = reach[i].count();
    }
    for (int i = 1; i <= n; i++)
    {
        if (!reach[i].test(i))
        {
            cout << "No\n";
            return;
        }
    }

    vector<int> order(n);
    for (int i = 0; i < n; i++)
        order[i] = i + 1;
    sort(order.begin(), order.end(),cmp);

    vector<Edge> edges;

    bool possible = true;
    for (int u = 1; u <= n; u++)
    {
        bitset<maxn> cov;
        cov.set(u);
        for (int v : order)
        {
            if (v == u)
                continue;
            // 如果 v 在 u 的可达集中，且还没被覆盖，那么 v 就是 u 的直接子节点
            if (reach[u].test(v) && !cov.test(v))
            {
                edges.push_back({u, v});
                cov |= reach[v]; 

                if (edges.size() > n - 1)
                {
                    possible = false;
                    break;
                }
            }
        }
        if (!possible)
            break;
        if (cov != reach[u])
        {
            possible = false;
            break;
        }
    }

    if (!possible || edges.size() != n - 1)
    {
        cout << "No\n";
        return;
    }

    // 并查集判连通与无环
    vector<int> parent(n + 1);
    for (int i = 1; i <= n; i++)
        parent[i] = i;

    auto find = [&](auto &self, int i) -> int
    {
        return parent[i] == i ? i : parent[i] = self(self, parent[i]);
    };
    auto unite = [&](int i, int j)
    {
        int root_i = find(find, i);
        int root_j = find(find, j);
        if (root_i != root_j)
        {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    };
    for (auto &e : edges)
    {
        if (!unite(e.u, e.v))
        { // 出现环
            possible = false;
            break;
        }
    }
    if (!possible)
    {
        cout << "No\n";
        return;
    }

    // VVI adj(n + 1);
    // for (auto &e : edges)
    // {
    //     adj[e.u].push_back(e.v);
    // }
    // for (int i = 1; i <= n; i++)
    // {
    //     bitset<maxn> actual;
    //     vector<int> stack;
    //     stack.push_back(i);
    //     actual.set(i);

    //     while (!stack.empty())
    //     {
    //         int curr = stack.back();
    //         stack.pop_back();
    //         for (int nxt : adj[curr])
    //         {
    //             if (!actual.test(nxt))
    //             {
    //                 actual.set(nxt);
    //                 stack.push_back(nxt);
    //             }
    //         }
    //     }
    //     if (actual != reach[i])
    //     { 
    //         cout << "No\n";
    //         return;
    //     }
    // }
    cout << "Yes\n";
    for (auto &e : edges)
    {
        cout << e.u << " " << e.v << "\n";
    }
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
