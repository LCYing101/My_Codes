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
const int maxn = 1e5 * 4 + 5, INF = 0x7f7f7f7f;
int n, m, q, a[1e5 + 5], b[1e5 + 5];
bool all = 1;
/* 定义全局变量 */
struct sgt1 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = max(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = a[l];
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = -INF;
        if (L <= m)
            ret = max(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = max(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} A_max;
struct sgt2 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = max(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = b[l];
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = -INF;
        if (L <= m)
            ret = max(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = max(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} B_max;
struct sgt3 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = min(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = a[l];
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = INF;
        if (L <= m)
            ret = min(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = min(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} A_min, B_min;
struct sgt4 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = min(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = b[l];
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = INF;
        if (L <= m)
            ret = min(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = min(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} B_min;
struct sgt5 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = max(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = a[l];
        if (tr[rt] < 0)
            tr[rt] = INF;
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = INF;
        if (L <= m)
            ret = min(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = min(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} A_ffmin;
struct sgt6 // Amax,Bmax
{
    int tr[maxn];
    int ls(int p) { return p << 1; }
    int rs(int p) { return (p << 1) + 1; }
    int mid(int l, int r) { return (l + r) >> 1; }
    void pushup(int p) { tr[p] = max(tr[ls(p)] + tr[rs(p)]); }
    void build(int l, int r, int rt)
    {
        if (l == r)
            tr[rt] = a[l];
        if (tr[rt] > 0)
            tr[rt] = -INF;
        int m = mid(l, r);
        build(l, m, ls(rt));
        build(m + 1, r, rs(rt));
        pushup(rt);
    }
    int query(int L, int R, int l, int r, int p)
    {
        if (L <= l && r <= R)
            return tr[p];
        int m = mid(l, r), ret = -INF;
        if (L <= m)
            ret = max(query(L, R, l, m, ls(p)), ret);
        if (m + 1 <= R)
            ret = max(query(L, R, m + 1, r, rs(p)), ret);
        return ret;
    }
} A_fmax;
void init()
{
    cin >> n >> m >> q;
    F(n)
    cin >> a[i];
    F(m)
    cin >> b[i]; // A_max,B_max,A_min,B_min,A_ffmin,A_fmax
    A_max.build(1, n, 1);
    A_min.build(1, n, 1);
    A_ffmin.build(1, n, 1);
    A_fmax.build(1, n, 1);
    B_max.build(1, m, 1);
    B_min.build(1, m, 1);
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    ll temp1, temp2;
    while (q--)
    {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        int tt = B_min.query(1, m, l2, r2, 1);
        if (tt >= 0)
            temp1 = tt * A_max.query(1, n, l1, r1, 1);
        else
            temp1 = A_ffmin.query(1, n, l1, r1, 1) * tt;
        tt = B_max.query(1, m, l2, r2, 1);
        if (tt >= 0)
            temp2 = A_fmax.query(1, n, l1, r1, 1) * tt;
        else
            temp2 = A_min.query(1, n, l1, r1, 1) * tt;
        cout << max(temp1, temp2) << endl;
    }
    return 0;
}