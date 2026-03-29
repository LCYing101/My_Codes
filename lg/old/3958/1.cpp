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
const int maxn = 1005;
int t, n[22], h[22], r[22];
bool step[22][maxn]; // step标记每个点是否走过
struct linklist
{
    struct edge
    {
        int u, v, w, next;
    } e[maxn * maxn + 1000];
    int h[maxn + 5], cnt = 1;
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
} e[22];
struct round
{
    int x, y, z;
    int flag = 0;
} rd[22][1005];
void init()
{
    cin >> t;
    F(t)
    {
        cin >> n[i] >> h[i] >> r[i];
        F3(j, 1, n[i])
        {
            int &x = rd[i][j].x, &y = rd[i][j].y, &z = rd[i][j].z;
            cin >> x >> y >> z;
        }
    }
}
double dis(ll x1, ll y1, ll z1, ll x2, ll y2, ll z2)
{
    return (double)sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2));
}
void pre(int num)
{ // 第几组数据
    F3(i, 1, n[num])
    {
        int &z = rd[num][i].z;
        int &flag = rd[num][i].flag;
        if (z + r[num] >= h[num] && z - r[num] <= 0) // 一步到位
            flag = 1;
        else if (z + r[num] >= h[num]) // 上表面
            flag = 2;
        else if (z - r[num] <= 0) // 下表面
            flag = 3;
    } // 标记了每个圆的特殊性
    F3(i, 1, n[num])
    {
        int &x1 = rd[num][i].x, &y1 = rd[num][i].y, &z1 = rd[num][i].z;
        F3(j, 1, n[num])
        {
            if (i == j)
                continue;
            int &x2 = rd[num][j].x, &y2 = rd[num][j].y, &z2 = rd[num][j].z;
            if (dis(x1, y1, z1, x2, y2, z2) <= 2 * r[num])
                e[num].add2(i, j); // 联通
        }
    } // 变成了一个图
}
bool dfs(int i, int j)
{
    step[i][j] = 1;
    for (int k = e[i].h[j]; ~k; k = e[i].e[k].next)
    { // u=j v
        int &v = e[i].e[k].v;
        if (step[i][v])
            continue; // 下一个点走不走
        if (rd[i][v].flag == 2)
            return 1; // 下一个点行不行
        if (dfs(i, v) == 1)
            return 1; // 走
    }
    return 0;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(t)
    {
        bool y = 0;
        pre(i);
        F3(j,1,n[i])
        {
            if (rd[i][j].flag == 1)
            {
                y = 1;
                break;
            }
            if (rd[i][j].flag == 3 && step[i][j] == 0)
            { // 以j为起点
                y = dfs(i, j);
                if(y) break;
            }
        }
        if (y)
            cout << "Yes" << endl;
        else
            cout << "No" << endl;
    }
    return 0;
}