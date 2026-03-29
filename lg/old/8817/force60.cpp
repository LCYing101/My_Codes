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
const int maxn = 2505, maxe = 1e4 + 5, maxk = 105; // 点与边的数量
int n, m, k, force[5];
ll sco[maxn], ans;
bool flag[maxn];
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
void init()
{
    cin >> n >> m >> k;
    int u, v;
    F(n - 1)
    cin >> sco[i + 1];
    F(m)
    {
        cin >> u >> v;
        e.add2(u, v);
    }
}
void k0_dfs(int pos, int num, ll sum)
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
            k0_dfs(v, num + 1, sum + sco[v]);
    }
}
int ins[maxn][maxn];
bool b_flag[maxn];
void bfs(int pos)
{
    memset(b_flag, 0, sizeof(b_flag));
    b_flag[pos] = 1;
    queue<int> q;
    for (int i = e.h[pos]; ~i; i = e[i].next)
    {
        q.push(e[i].v);
        ins[pos][e[i].v] = 1;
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
// void n4_dfs(int pos, int num)
// { // 已搜索num个
//     force[num] = pos;
//     if (num == 4)
//     {
//         flag[pos] = 0;
//         if (ins[pos][1] > k)
//             return;
//         ll crt = sco[force[1]] + sco[force[2]] +
//                  sco[force[3]] + sco[force[4]];
//         ans = max(ans, crt);
//         log(force[1], force[2], force[3], force[4], crt);
//         return;
//     }
//     flag[pos] = 1;
//     F3(i, 1, n)
//     {
//         if (!flag[i] && ins[pos][i] <= k)
//             n4_dfs(i, num + 1);
//     }
//     flag[pos] = 0;
// }
int main()
{
    init();
    memset(ins, 0x7f7f7f7f, sizeof(ins));
    F(n)
    bfs(i);
    log(ins[1][5]);
    if (k == 0)
    {
        k0_dfs(1, 0, 0);
        cout << ans << endl;
        return 0;
    }
    int &t = k;
        // n4_dfs(1, 0);
        for (int i = 2; i <= n; i++)
            for (int j = 2; j <= n; j++)
                for (int k = 2; k <= n; k++)
                    for (int l = 2; l <= n; l++)
                    {
                        if(i==k||i==l||j==l) continue;
                        if (ins[1][i] <= t + 1 && ins[i][j] <= t + 1 && ins[j][k] <= t + 1 && ins[k][l] <= t + 1 && ins[l][1] <= t + 1)
                        {
                            ll crt = sco[i] + sco[j] + sco[k] + sco[l];
                            log(i, j, k, l, crt);
                            ans = max(ans, crt);
                        }
                    }
        cout << ans << endl;
        return 0;
    return 0;
}