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
const int maxn = 2505, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
int n, m, k, sco[maxn];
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
bool b_flag[maxn];
int ins[maxn][maxn];
int pre[maxn];
void bfs(int pos)//pos==1
{
    memset(b_flag, 0, sizeof(b_flag));
    b_flag[pos] = 1;
    queue<int> q;
    for (int i = e.h[pos]; ~i; i = e[i].next)
    {
        q.push(e[i].v);
        ins[pos][e[i].v] = 1;
        pre[e[i].v]=1;
        b_flag[e[i].v] = 1;
    }
    while (!q.empty())
    {
        int &top = q.front();
        q.pop();
        for (int i = e.h[top]; ~i; i = e[i].next)
        {
            int &v = e[i].v;
            if (b_flag[v])
                continue;
            ins[pos][v] = ins[pos][top] + 1;
            
            q.push(v);
            b_flag[v] = 1;
        }
    }
}
void init()
{
    cin >> n >> m >> k;
    F(n - 1)
    cin >> sco[i + 1];
    int u, v;
    F(m)
    {
        cin >> u >> v;
        e.add2(u, v);
    }
}

int main(int argc, char *argv[])
{
    init();
    memset(ins, 0x7f7f7f7f, sizeof(ins));
    F(n)
    bfs(i);
    return 0;
}