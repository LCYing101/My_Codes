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
const int maxn = 10005, maxm = 10005, _max = 0x7f7f7f7f; // 点与边的数量
int n, m, flag[maxn];
queue<int> ans;
/* 定义全局变量 */
struct linklist
{
    struct edge
    {
        int u, v, w, next;
    } e[maxn + 5];
    int h[maxn + 5], cnt = 0;
    linklist() { memset(h, -1, sizeof(h)); }
    void add(int u, int v, int w = 0)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    void add2(int u, int v, int w = 0)
    {
        add(u, v, w);
        add(v, u, w);
    }
    edge operator[](int i) { return e[i]; }
} e;
void init()
{
    int u, v;
    cin >> n >> m;
    F(m)
    {
        cin >> u >> v;
        e.add2(u, v);
    }
}
void dfs(int s, int last)
{
    ans.push(s);
    flag[s] = 1;
    int a[10], cnt = 0, _min = last;
    memset(a, _max, sizeof(a));
    for (int i = e.h[s]; ~i; i = e[i].next)
    {
        int v = e[i].v;
        if (flag[v])
            continue;
        else
            a[cnt++] = v;
    }
    sort(a, a + cnt);
    for (int i = 0; i != cnt && a[i] != _max; i++)
    {
        if (flag[a[i]])
            continue;
        if (last == _max)
        {
            if (a[i + 1] == _max)
                dfs(a[i], _max);
            else if (!flag[a[i + 1]])
                dfs(a[i], a[i + 1]);
            else
                dfs(a[i], _max);
        }
        else if (a[i] > last && !flag[last])
        {
            dfs(last, a[i]);
        }
        else
        {
            if (flag[last])
                _min = a[i + 1];
            else
                _min = min(a[i + 1], last);
            dfs(a[i], _min);
        }
    }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    dfs(1, _max);
    while (!ans.empty())
    {
        cout << ans.front() << " ";
        ans.pop();
    }
    return 0;
}