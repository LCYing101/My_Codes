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
const int maxn = 1e5 + 5, maxe = 5 * 1e5 + 5, _mod = 998244353; // 点与边的数量
int n, m;
/* 定义全局变量 */
struct linklist
{
    struct edge
    {
        int u, v, w, next;
    };
    edge e[maxe];
    int h[maxn], cnt;
    linklist()
    {
        memset(h, -1, sizeof(h));
        cnt = 0;
    }
    void add(int u, int v, int w = 0)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    edge &operator[](int i)
    {
        return e[i];
    }
} e;
void init()
{
    cin >> n >> m;
    int tmp, tmp2;
    F(n)
    {
        cin >> tmp;
        F3(j, 1, tmp)
        {
            cin >> tmp2;
            e.add(i, tmp2);
        }
    }
}
// 1~m 污水接收口
struct spe
{
    int bh, fz, fm;
};
void bfs(int s)
{
    queue<spe> q;
    q.push({1, 1, 1});
    while (!q.empty())
    {
        int &top = q.top();
        for (int i = h[top]; ~i; i = e[i].next)
        {
            q.push(e[i].v);
        }
        q.pop();
    }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    if (m == 1)
    {
        bfs(1);
    }
    return 0;
}