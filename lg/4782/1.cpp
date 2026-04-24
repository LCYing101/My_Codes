#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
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

const int maxn = 2e6 + 5;

/* 定义全局变量 */
int vis[maxn], dfn[maxn], low[maxn];
bool in_stack[maxn];
int scc_cnt, scc[maxn];
struct Stack
{
    int sta[maxn], cnt = 0;
    int top() { return sta[cnt]; }
    int size() { return cnt; }
    void pop() { in_stack[sta[cnt--]] = 0; }
    void push(int k) { sta[++cnt] = k, in_stack[k] = 1; }
} s;
void tarjan(int u, int &cnt, VVI &a)
{
    vis[u] = 1;
    dfn[u] = low[u] = ++cnt;
    s.push(u);

    for (auto &v : a[u])
    {
        if (!vis[v])
        {
            tarjan(v, cnt, a);
            low[u] = min(low[u], low[v]);
        }
        else if (in_stack[v])
        {
            low[u] = min(low[u], dfn[v]);
        }
    }
    // 发现一个强连通分量 dfs退栈顺序也就是拓扑逆序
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
    int n, m;
    cin >> n >> m;
    VVI mp(n * 2 + 5);
    int i, a, j, b;
    while (m--)
    {
        cin >> i >> a >> j >> b;
        //
        if (a && b)
            mp[i + n].push_back(j), mp[j + n].push_back(i);
        else if (a && !b) // a | \neg b
            mp[i + n].push_back(j + n), mp[j].push_back(i);
        else if (!a && b) // \neg a | b
            mp[j + n].push_back(i + n), mp[i].push_back(j);
        else
            mp[i].push_back(j + n), mp[j].push_back(i + n);
    }

    // 注意点数为2*n
    int cnt = 0;
    F(2 * n)
    {
        if (!vis[i])
            tarjan(i, cnt, mp);
        if (i <= n && scc[i] == scc[i + n])
        {
            cout << "IMPOSSIBLE\n";
            return;
        }
    }
    cout << "POSSIBLE\n";
    F(n)
    cout << (scc[i] < scc[i + n]) << ' ';
    cout << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}