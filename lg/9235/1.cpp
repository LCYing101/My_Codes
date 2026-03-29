#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

/////////////// log,调试用
#define __LOG_INFO__ "[" \
                         << "Ln " << __LINE__ << "]: "

// #ifdef DEBUG
// #define log(...)               \
//     std::cerr << __LOG_INFO__; \
//     __debug_with_arg_name(std::cerr, #__VA_ARGS__, __VA_ARGS__)
// #else
// #define log(...)
// #endif

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1)
{

    O << args_str << "=" << arg1 << '\n';
}

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1, T2 &&...args)
{
    auto p1 = args_str.find_first_of(",");
    O << args_str.substr(0, p1) << "=" << arg1 << ',';
    __debug_with_arg_name(O, args_str.substr(p1 + 1), std::forward<T2>(args)...);
}
///////////////////////
const int maxn = 1e5 + 5, maxe = 3 * 1e5 + 5, _mod = 998244353; // 点与边的数量
int n, m, q;
/* 定义全局变量 */
struct edge
{
    int u, v, w, next;
};
struct linklist
{
    edge e[maxe * 2];
    int cnt;
    int h[maxn];
    linklist()
    {
        cnt = 0;
        memset(h, -1, sizeof(h));
    }
    void add(int u, int v, int w)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    void add2(int u, int v, int w)
    {
        add(u, v, w);
        add(v, u, w);
    }
} e, e2;
bool cmp(edge &e1, edge &e2)
{
    return e1.w > e2.w;
}
struct Unionfindset
{
    int fa[maxn];
    void init()
    {
        F(maxn)
        fa[i] = i;
    }
    int find(int x)
    {
        if (fa[x] == x)
            return x;
        return fa[x] = find(fa[x]);
    }
    void merge(int a, int b) { fa[find(a)] = find(b); }
} ufs;
void kruscal()
{
    int num = 0;
    sort(e.e, e.e + e.cnt + 1, cmp);
    F3(i, 0, e.cnt)
    {
        int &u = e.e[i].u, &v = e.e[i].v, &w = e.e[i].w;
        if (ufs.find(u) != ufs.find(v))
        {
            e2.add2(u, v, w);
            // log(u,v,w);
            // cout << u << " " << v << " " << w;
            num++;
            ufs.merge(u, v);
        }
        if (num == n - 1)
            break;
    }
};
void init()
{
    cin >> n >> m >> q;
    int u, v, w;
    F(m)
    {
        cin >> u >> v >> w;
        e.add(u, v, w);
    }
}
bool flag[maxn];
struct Lca
{
    int N, d[maxn], f[maxn][50], cost[maxn][50]; // f[i][j] i点的2^j祖先
    void init()
    {
        memset(cost, 0x7f7f7f7f, sizeof(cost));
        memset(flag, 0, sizeof(flag));
        N = log(n) / log(2) + 1;
        F3(i, 1, n)
        {
            if (flag[i])
                continue;
            dfs(i, 0, 1);
        }
    }

    // 树上的遍历来求 f[][] 与d[]每个点的深度
    void dfs(int u, int fa, int dep)
    {
        d[u] = dep;
        f[u][0] = fa;
        // 显示u点到root路径上的点都已经求出来f[][]
        for (int j = 1; j <= N; ++j)
        {
            f[u][j] = f[f[u][j - 1]][j - 1];
            cost[u][j] = min(cost[u][j - 1], cost[f[u][j - 1]][j - 1]);
        }
        for (int i = e2.h[u]; ~i; i = e2.e[i].next)
        {
            int &v = e2.e[i].v, &w = e2.e[i].w;
            if (v == fa)
                continue; // 是父亲 就什么也不做
            flag[v] = 1;
            cost[v][0] = w;
            dfs(v, u, dep + 1);
        }
    }

    // 重载(),找到两个点的lca
    int operator()(int a, int b)
    {
        int fee = 0x7f7f7f7f;
        if (d[a] > d[b])
            swap(a, b);              // 保证b是深的点
        for (int i = N; i >= 0; --i) // b 跳到和a一样深
            if (d[f[b][i]] >= d[a])  // a深度以下是可行区域,包括a
            {
                fee = min(fee, cost[b][i]);
                b = f[b][i];
            }
        if (a == b)
            return fee;              // 在同一条链上
        for (int i = N; i >= 0; --i) // 同时跳
            if (f[a][i] != f[b][i])  // 不相同就跳
            {
                fee = min(fee, min(cost[a][i], cost[b][i]));
                a = f[a][i], b = f[b][i];
            }
        fee = min(fee, min(cost[a][0], cost[b][0]));
        return fee; // 返回停下来时候的父亲，就是lca
    }
} lca;
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    ufs.init();
    init();
    kruscal();
    int x, y;
    lca.init();
    F(q)
    {
        cin >> x >> y;
        if (ufs.find(x) != ufs.find(y))
        {
            cout << "-1" << endl;
            continue;
        }
        cout << lca(x, y) << endl;
    }
    return 0;
}