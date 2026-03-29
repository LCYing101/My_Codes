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

#ifdef DEBUG
#define log(...)               \
    std::cerr << __LOG_INFO__; \
    __debug_with_arg_name(std::cerr, #__VA_ARGS__, __VA_ARGS__)
#else
#define log(...)
#endif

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
const int maxn = 2505, maxe = 10005, _mod = 998244353; // 点与边的数量
int n, m, k, flag[maxn];
ll sco[maxn], ans;
/* 定义全局变量 */
struct linklist
{
    struct edge
    {
        int u, v, w, next;
    } e[2 * maxe];
    int h[maxn], cnt = 0;
    linklist()
    {
        memset(h, -1, sizeof(h));
    }
    void add(int u, int v, int w = 1)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    void add2(int u, int v, int w = 1)
    {
        add(u, v, w);
        add(v, u, w);
    }
    edge &operator[](int i)
    {
        return e[i];
    }
} e;
// struct dijkstra
// {
//     int dis[maxn];
//     bool vis[maxn];
//     typedef pair<int, int> P; // 第一个存储距离，第二个编号
//     priority_queue<P, vector<P>, greater<P>> q;
//     priority_queue<P, vector<P>, less<P>> q2; // q2放最大到最小的可到分数
//     dijkstra()
//     {
//         memset(dis, 0x7f, sizeof(dis));
//         memset(vis, 0, sizeof(vis));
//     }
//     void work(int s)
//     {
//         dis[s] = 0;
//         q.push(make_pair(0, s));
//         while (!q.empty())
//         {
//             int uu = q.top().second;
//             q.pop();
//             if (vis[uu])
//                 continue;
//             vis[uu] = 1;

//             q2.push(sco[uu], uu);
//             for (int i = e.h[uu]; ~i; i = e[i].next)
//             {
//                 int &v = e[i].v, &w = e[i].w;
//                 if (vis[v] == 0 && dis[uu] + w < dis[v])
//                 {
//                     dis[v] = dis[uu] + w;
//                     q.push(make_pair(dis[v], v));
//                 }
//             }
//         }
//     }
// } d[8];
void init()
{
    cin >> n >> m >> k;
    F3(i, 2, n)
    cin >> sco[i];
    int x, y;
    F(m)
    {
        cin >> x >> y;
        e.add2(x, y);
    }
}
void dfs(int pos, int num, ll sum)
{ // 出发位置和此时经过的景点数和总分 特判k=0
    if (num == 4)
    {
        for (int i = e.h[pos]; ~i; i = e[i].next)
        {
            int &v = e[i].v;
            if (v == 1)
                ans = max(ans, sum);
        }
        return;
    }
    for (int i = e.h[pos]; ~i; i = e[i].next)
    {
        int &v = e[i].v;
        if (v != pos && v != 1)
            dfs(v, num + 1, sum + sco[v]);
    }
}
// void bfs(int pos)
// {
//     queue<int> q;
//     bool flag[maxn];
//     flag[pos] = 1;
//     for (int i = e.h[i]; ~i; i = e[i].next)
//     {
//         int &v = e[i].v;
//         if (flag[v])
//             continue;
//         flag[v] = 1;
//         q.push(v);

//     }
// }
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    if (k == 0)
    {
        dfs(1, 0, 0);
        cout << ans << endl;
    } // pts 35
    // else
    // {
    //     F(n)
    //     {
    //         bfs(i);
    //     }
    // }
    return 0;
}