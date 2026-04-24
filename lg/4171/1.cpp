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
int dfn[maxn], low[maxn];
bool in_stack[maxn], vis[maxn];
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
int to_num(string s)
{
    int sz = s.size();
    int num = 0;
    F3(i, 1, sz - 1)
    num = num * 10 + (s[i] - '0');
    return num;
}
void solve()
{
    int n, m;
    cin >> n >> m;
    VVI mp(n * 2 + 5);
    // init
    scc_cnt = s.cnt = 0;
    memset(vis, 0, sizeof(vis));
    memset(scc, 0, sizeof(scc));
    memset(dfn, 0, sizeof(dfn));
    memset(low, 0, sizeof(low));
    memset(in_stack, 0, sizeof(in_stack));
    //--end
    string s1, s2;
    while (m--)
    {
        cin >> s1 >> s2;
        int a = (s1[0] == 'm'), b = (s2[0] == 'm'), i = to_num(s1), j = to_num(s2);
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
            cout << "BAD\n";
            return;
        }
    }
    cout << "GOOD\n";
    // F(n)
    // cout << (scc[i] < scc[i + n]) << ' ';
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