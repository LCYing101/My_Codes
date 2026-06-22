#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
struct Node
{
    int val, id;
    int ls, rs;
    int dis;
} tr[maxn];
int fa[maxn];
int find(int x)
{
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
// 合并x y为根的两个堆 返回新根
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    // 堆
    if (tr[x].val < tr[y].val)
        swap(x, y);
    // 合并
    tr[x].rs = merge(tr[x].rs, y);
    // 左偏树
    if (tr[tr[x].ls].dis < tr[tr[x].rs].dis)
        swap(tr[x].ls, tr[x].rs);
    tr[x].dis = tr[tr[x].rs].dis + 1;
    return x;
}
// 弹出根节点x 返回新根
// 先在堆内完成更新再合并的
int halve(int x) {
    int l = tr[x].ls, r = tr[x].rs;
    tr[x].val /= 2;
    // 弹出堆顶
    tr[x].ls = tr[x].rs = tr[x].dis = 0;
    int rt = merge(l, r);
    // 记得判空
    if (l) fa[l] = rt;
    if (r) fa[r] = rt;
    int final_rt = merge(rt, x);
    if (rt) fa[rt] = final_rt;
    fa[x] = final_rt;
    return final_rt;
}
int n;
void solve()
{
    int m;
    tr[0].dis = 0; // 0为空节点
    // init
    F(n)
    {
        cin >> tr[i].val;
        tr[i].id = i, tr[i].ls = tr[i].rs = tr[i].dis = 0;
        fa[i] = i;
    }
    // main
    cin >> m;
    int x, y;
    while (m--)
    {
        cin >> x >> y;
        int fx = find(x), fy = find(y);
        if (fx == fy)
        {
            cout << -1 << endl;
            continue;
        }
        // 先弹出再合并保证O(logn)
        int rt_x = halve(fx);
        int rt_y = halve(fy);
        // 合并堆
        int rt = merge(rt_x, rt_y);
        fa[rt_x] = fa[rt_y] = rt;
        cout << tr[rt].val << '\n';
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    while (cin >> n)
        solve();

    return 0;
}