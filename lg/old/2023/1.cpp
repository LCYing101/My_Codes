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
const int maxn = 1e5 + 5, maxe = 1e6 + 5; // 点与边的数量
int n, _mod, op, m;
/* 定义全局变量 */
struct sgt
{
    int tr[maxn * 4], fa[4 * maxn], fx[4 * maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) | 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    sgt()
    {
        F(4 * maxn - 5)
        fx[i] = 1;
    }
    void pushup(int p) { tr[p] = (tr[ls(p)] + tr[rs(p)]) % _mod; }
    void pdx(int p, int v)
    {
        fa[p] *= v;
        fa[p] %= _mod;
        fx[p] *= v;
        fx[p] %= _mod;
        tr[p] *= v;
        tr[p] %= _mod;
    }
    void pushdown(int p, int len)
    {
        if (fx[p] != 1)
        {
            pdx(ls(p), fx[p]);
            pdx(rs(p), fx[p]);
            fx[p] = 1;
        }
        if (fa[p] != 0)
        {
            fa[ls(p)] += fa[p];
            fa[ls(p)] %= _mod;
            tr[ls(p)] += (len - (len >> 1)) * fa[p];
            tr[ls(p)] %= _mod;

            fa[rs(p)] += fa[p];
            fa[rs(p)] %= _mod;
            tr[rs(p)] += (len >> 1) * fa[p];
            tr[rs(p)] %= _mod;

            fa[p] = 0;
        }
    }
    void build(int l, int r, int p)
    {
        if (l == r)
        {
            cin >> tr[p];
            return;
        }
        int m = mid(l, r);
        build(l, m, ls(p));
        build(m + 1, r, rs(p));
        pushup(p);
    }
    void debug(int l, int r, int p)
    {
        log(l, r, p, tr[p]);
        if (l == r)
            return;
        int m = mid(l, r);
        debug(l, m, ls(p));
        debug(m + 1, r, rs(p));
    }
    void update(int L, int R, int l, int r, int v, int p)
    {
        if (L <= l && r <= R)
        {
            if (op == 1) // 1乘法
                pdx(p, v);
            else
            { // 2 加法
                fa[p] += v;
                fa[p] %= _mod;
                tr[p] += (r - l + 1) * v;
                tr[p] %= _mod;
            }
        }
        pushdown(p, r - l + 1);
        int m = mid(l, r);
        if (L <= m)
            update(L, R, l, m, v, ls(p));
        if (m + 1 <= R)
            update(L, R, m + 1, r, v, rs(p));
        pushup(p);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        pushdown(p, r - l + 1);
        int m = mid(l, r);
        ll ret = 0;
        if (L <= m)
            ret = (ret + query(L, R, l, m, ls(p))) % _mod;
        if (m + 1 <= R)
            ret = (ret + query(L, R, m + 1, r, rs(p))) % _mod;
        return ret;
    }
} sgt;
void init()
{
    cin >> n >> _mod;
    sgt.build(1, n, 1);
    cin >> m;
}
int main(int argc, char *argv[])
{
    init();
    int t, g, c;
    F(m)
    {
        sgt.debug(1, n, 1);
        cin >> op;
        if (op == 1)
        {
            cin >> t >> g >> c;
            sgt.update(t, g, 1, n, c, 1);
        }
        else if (op == 2)
        {
            cin >> t >> g >> c;
            sgt.update(t, g, 1, n, c, 1);
        }
        else
        {
            cin >> t >> g;
            cout << sgt.query(1, n, t, g, 1) % _mod << endl;
        }
    }
    return 0;
}