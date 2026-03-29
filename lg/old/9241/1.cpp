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
const int maxn = 1e6 + 5, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
int t, n, vis[13];
bool ans;
/* 定义全局变量 */

void init()
{
    cin >> t;
}
struct Node
{
    int l, r, w; // l最早开始时间 r最晚开始时间 w降落时间
} p[13];
void dfs(int last, int deep, int crt_time)
{
    if (deep == n)
        ans = 1; // 边界1
    vis[last] = 1;
    for (int i = 1; i <= n; i++)
    {
        if (!vis[i] && crt_time > p[i].r)
        {
            vis[last] = 0;
            return; // 边界2
        }
        if (!vis[i] && crt_time >= p[i].l)
            dfs(i, deep + 1, crt_time + p[i].w);
        if (!vis[i] && crt_time < p[i].l)
            dfs(i, deep + 1, p[i].l + p[i].w);
    }
    vis[last] = 0;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    while (t--)
    {
        ans = 0;
        memset(vis, 0, sizeof(vis));
        cin >> n;
        F(n)
        {
            cin >> p[i].l >> p[i].r >> p[i].w;
            p[i].r += p[i].l;
        }
        dfs(0, 0, 0);
        if (ans)
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }
    return 0;
}