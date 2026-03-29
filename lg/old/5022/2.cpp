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
///////////////////////60分删边出错
const int maxn = 10005, maxm = 10005, _max = 0x7f7f7f7f; // 点与边的数量
int n, m, flag[maxn];
queue<int> ans;
string ans2[10005];
pair<int, int> p[maxm];
/* 定义全局变量 */

struct linklist
{
    struct edge
    {
        int u, v, w, next;
    } e[maxn + 5];
    int h[maxn + 5], cnt = 0;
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
    if (m == n - 1)
        F(m)
        {
            cin >> u >> v;
            e.add2(u, v);
        }
    else
        F(m)
    cin >> p[i].first >> p[i].second;
}
void dfs(int s)
{
    ans.push(s);
    flag[s] = 1;
    int a[20], cnt = 0;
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
    for (int i = 0; i < cnt; i++)
        dfs(a[i]);
}
void pre()
{
    memset(e.h, -1, sizeof(e.h));
    e.cnt = 0;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    if (m == n - 1)
    {
        dfs(1);
        while (!ans.empty())
        {
            cout << ans.front() << " ";
            ans.pop();
        }
    }
    else
    {
        F3(i, 1, m) // 枚举删边
        {
            pre();
            F3(j, 1, m)
            if (i == j)
                continue;
            else
                e.add2(p[j].first, p[j].second);

            dfs(1);
            int cnt = 0;
            while (!ans.empty())
            {
                ans2[i][cnt++] = ans.front();
                ans.pop();
            }
        }
        sort(ans2 + 1, ans2 + m + 1);
        int cnt = 0;
        F3(j, 1, m)
        if (ans2[j].size() == m)
        {
            for (int i = 0; i < ans2[j].size(); i++)
            {
                cout << ans2[1][i] << " ";
            }
            break;
        }
    }
    return 0;
}