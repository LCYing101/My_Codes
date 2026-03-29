#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 1e5 + 5;
int n, m, tr[maxn], itr[maxn], a[maxn];
/* 定义全局变量 */
int lowbit(int p) { return p & (-p); }
int left(int p) { return p - lowbit(p); }
int fa(int p) { return p + lowbit(p); }
void update(int p, int v, int vv)
{
    if (p <= n)
        tr[p] += v, itr[p] += vv, update(fa(p), v, vv);
} // tr是差分数组的树状数组 itr是加权差分数组的树状数组
int pre_sum(int p, int tt[]) // 单点查询原数组 && 区间查询差分/加权差分
{
    return p == 0 ? 0 : tt[p] + pre_sum(left(p), tt);
}
int pre2_sum(int p) // 区间查询原数组
{
    return (p + 1) * pre_sum(p, tr) - pre_sum(p, itr);
}
void solve()
{
    cin >> n >> m;
    F(n)
    {
        cin >> a[i];
        update(i, a[i] - a[i - 1], i * (a[i] - a[i - 1]));
    }
    int op, x, y, k;
    F(m)
    {
        cin >> op;
        if (op == 1)
        {
            cin >> x >> y >> k;
            update(x, k, x * k), update(y + 1, -k, (y + 1) * (-k));
        }
        else
        {
            cin >> x >> y;
            cout << pre2_sum(y) - pre2_sum(x - 1) << endl;
        }
        // printf("i = %lld ", i);
        // putchar('\n');
        // F(n)
        // printf("a[%lld] = %lld ", i, pre_sum(i, tr));
        // putchar('\n');
        // F(n)
        // printf("tr[%lld] = %lld ", i, tr[i]);
        // putchar('\n');
        // F(n)
        // printf("itr[%lld] = %lld ", i, itr[i]);
        // putchar('\n');
        // F(n)
        // printf("pre[%lld] = %lld ", i, pre2_sum(i));
        // putchar('\n');
    }
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();

    return 0;
}