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
const int maxn = 1e5 * 4 + 5, maxe = 1e6 + 5, _mod = 998244353, inf = 0x7f7f7f7f; // 点与边的数量
int n, m, q;
/* 定义全局变量 */
struct sgt
{
    int tr_max[maxn], tr_min[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p)
    {
        tr_max[p] = max(tr_max[ls(p)], tr_max[rs(p)]);
        tr_min[p] = min(tr_min[ls(p)], tr_min[rs(p)]);
    }
    void build(int l, int r, int rt)
    {
        if (l == r)
        {
            cin >> tr_max[rt];
            tr_min[rt] = tr_max[rt];
            return;
        }
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int f_max(int L, int R, int l, int r, int k)
    {
        if (L <= l && r <= R)
            return tr_max[k];
        int m = mid(l, r), ret = -inf;
        if (L <= m)
            ret = max(ret, f_max(L, R, l, m, ls(k)));
        if (R >= m + 1)
            ret = max(ret, f_max(L, R, m+1, r, rs(k)));
        return ret;
    }
    int f_min(int L, int R, int l, int r, int k)
    {
        if (L <= l && r <= R)
            return tr_min[k];
        int m = mid(l, r), ret = inf;
        if (L <= m)
            ret = min(ret, f_min(L, R, l, m, ls(k)));
        if (R >= m + 1)
            ret = min(ret, f_min(L, R, m+1, r, rs(k)));
        return ret;
    }
} sgt_a, sgt_b;
void init()
{
    cin >> n >> m >> q;
    sgt_a.build(1, n, 1);
    sgt_b.build(1, m, 1);
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    while (q--)
    {
        int l1, l2, r1, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        // L总是选最大 Q总是选最小
        cout << sgt_a.f_max(l1, r1, 1, n, 1) *
                    sgt_b.f_min(l2, r2, 1, m, 1)
             << endl;
    }
    return 0;
}