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
const int maxn = 5 * 1e5 + 5, maxe = 5 * 1e5 + 5, _mod = 998244353; // 点与边的数量
int n, m, qn, ind[maxn], outd[maxn];
/* 定义全局变量 */
struct crt_case
{
    int t, u, v;
} q[maxn];
struct linklist
{
    struct edge
    {
        int u, v, w, next;
        bool use = 1;
    } e[2 * maxe];
    int h[maxn], cnt = 0;
    linklist() { memset(h, -1, sizeof(h)); }
    void add(int u, int v, int w = 0)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    edge &operator[](int i) { return e[i]; }
} e;
void init()
{
    int u, v;
    cin >> n >> m;
    F(m)
    {
        cin >> u >> v;
        ind[v]++, outd[u]++;
        e.add(u, v);
    }
    cin >> qn;
    F(qn)
    {
        cin >> q[i].t;
        switch (q[i].t)
        {
        case 1:
            cin >> q[i].u >> q[i].v;
        case 2:
            cin >> q[i].u;
        case 3:
            cin >> q[i].u >> q[i].v;
        case 4:
            cin >> q[i].u;
        }
    }
}

int main(int argc, char *argv[])
{
    init();
    F3(i, 1, qn)
    {
        int &t = q[i].t, &uu = q[i].u, &vv = q[i].v;
        switch (t)
        {
        case 1:
        {
            for (int i = e.h[uu]; ~i; i = e[i].next)
                if (e[i].v == vv)
                    e[i].use = 0;
            // outd[uu]--, ind[vv]--;
        }
        case 2:
        {
            ind[uu] = 0;
            for (int i = 0; i <= e.cnt; i++)
            {
                if (e[i].v == uu && e[i].use == 1)
                    e[i].use = 0, outd[e[i].u]--;
            }
        }
        case 3:
        {
            for (int i = e.h[uu]; ~i; i = e[i].next)
                if (e[i].v == vv)
                    e[i].use = 1;
            outd[uu]++, ind[vv]++;
        }
        case 4:
        {
            for (int i = 0; i <= e.cnt; i++)
            {
                if (e[i].v == uu && e[i].use == 0)
                    e[i].use = 1, outd[e[i].u]++, ind[e[i].v]++;
            }
        }
        }
        bool yes = 1;
        F(n) if(ind[i]>=1&&outd[i]!=1) yes=0;
        if (yes)
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }
    return 0;
}