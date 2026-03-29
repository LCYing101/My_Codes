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
const int maxn = 1e4 + 5, maxe = 2e5 + 5, _mod = 998244353; // 点与边的数量
int n, m, s, t;
/* 定义全局变量 */
struct edge
{
    int u, v, next;
};
struct linklist
{
    edge e[maxe];
    int h[maxn], cnt = 0;
    linklist()
    {
        memset(h, -1, sizeof(h));
    }
    void add(int u, int v)
    {
        e[cnt] = {u, v, h[u]};
        h[u] = cnt++;
    }
} e1, e2; // zheng fan
void init()
{
    cin >> n >> m;
    int x, y;
    F(m)
    {
        cin >> x >> y;
        e1.add(x, y);
        e2.add(y, x);
    }
    cin >> s >> t;
}
bool flag[maxn], inroad[maxn];
void fan_bfs()
{ // e2 from t
    queue<int> q;
    q.push(t);
    flag[t] = 1;
    inroad[t] = 1;
    while (!q.empty()) // 反图找到所有可能在路上的点
    {
        int top = q.front();
        q.pop();
        for (int i = e2.h[top]; ~i; i = e2.e[i].next)
        {
            int &v = e2.e[i].v;
            if (!flag[v])
            {
                inroad[v] = flag[v] = 1;
                q.push(v);
            }
        }
    }
    // 顺便
    for (int i = 1; i <= n; i++)
    {
        if (flag[i])
        {
            for (int j = e1.h[i]; ~j; j = e1.e[j].next)
            {
                int &v = e1.e[j].v;
                if (!flag[v])
                    inroad[i] = 0;
            }
        }
    }
}
int dis[maxn];
int zheng_bfs()
{ // e1 from s
    memset(dis, 0x7f, sizeof(dis));
    queue<int> q;
    q.push(s);
    dis[s] = 0;
    while (!q.empty())
    {
        int top = q.front();
        q.pop();
        for (int i = e1.h[top]; ~i; i = e1.e[i].next)
        {
            int &v = e1.e[i].v;
            if (!inroad[v] || dis[v] != 0x7f7f7f7f)
                continue;
            q.push(v);
            dis[v] = dis[top] + 1;
        }
    }
    if (dis[t] == 0x7f7f7f7f)
        return -1;
    return dis[t];
}
int main(int argc, char *argv[])
{
    init();
    fan_bfs();
    // F(n) cout<<flag[i]<<" ";
    if (!inroad[s])
        cout << -1 << endl;
    else
    {
        // cout << "ok" << endl;
        cout << zheng_bfs() << endl;
    }
    return 0;
}