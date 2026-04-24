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

const int maxn = 1e3 + 5;

/* 定义全局变量 */
int dfn[maxn], low[maxn], scc[maxn], scc_cnt, scc_id[maxn];
bool vis[maxn], in_stack[maxn];

struct Stack
{
    int sta[maxn], cnt = 0;
    void push(int u)
    {
        sta[++cnt] = u;
        in_stack[u] = 1;
    }
    int size() { return cnt; }
    void pop()
    {
        in_stack[sta[cnt--]] = 0;
    }
    int top() { return sta[cnt]; }
} s;

void dfs(int u, int &cnt, VVI &a)
{
    vis[u] = 1;
    dfn[u] = low[u] = ++cnt; // 修复：这里应该是 ++cnt，保证 dfn 从 1 开始且唯一
    s.push(u);

    for (auto &v : a[u])
    {
        if (!vis[v])
        {
            dfs(v, cnt, a);
            low[u] = min(low[u], low[v]);
        }
        else if (in_stack[v])
        {
            low[u] = min(low[u], dfn[v]);
        }
    }
    // 发现一个强连通分量
    if (dfn[u] == low[u])
    {
        scc_cnt++;
        while (true)
        {
            int v = s.top();
            s.pop();
            scc[v] = scc_cnt;
            if (v == u)
                break;
        }
    }
}

void solve()
{
    int n;
    cin >> n;
    VVI a(n + 1);

    F(n)
    {
        int tmp;
        while ((cin >> tmp) && tmp)
        {
            a[i].emplace_back(tmp);
        }
    }

    int cnt = 0;
    F(n)
    {
        if (!vis[i])
        {
            dfs(i, cnt, a);
        }
    }

    VI in_scc(scc_cnt + 1, 0);
    VI out_scc(scc_cnt + 1, 0);

    for (int u = 1; u <= n; ++u)
    {
        for (int v : a[u])
        {
            if (scc[u] != scc[v]) //是跨 SCC 的边
            {
                out_scc[scc[u]]++;
                in_scc[scc[v]]++;
            }
        }
    }
    int zero_in = 0, zero_out = 0;
    for (int i = 1; i <= scc_cnt; ++i)
    {
        if (in_scc[i] == 0)
            zero_in++;
        if (out_scc[i] == 0)
            zero_out++;
    }
    if (scc_cnt == 1)
    {
        cout << 1 << endl
             << 0 << endl;
    }
    else
    {
        cout << zero_in << endl;
        cout << max(zero_in, zero_out) << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}