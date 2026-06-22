#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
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
bool deleted[maxn];
int find(int x)
{
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
// 合并x y为根的两个堆 返回新根
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    // 维护小根堆的性质(+编号小)
    if (tr[x].val > tr[y].val || (tr[x].val == tr[y].val && tr[x].id > tr[y].id))
        swap(x, y); // 注意交换x y 不是tr[x] tr[y]
    // 向右子树合并
    tr[x].rs = merge(tr[x].rs, y);
    // 维护左偏树的性质
    if (tr[tr[x].ls].dis < tr[tr[x].rs].dis)
        swap(tr[x].ls, tr[x].rs);
    tr[x].dis = tr[tr[x].rs].dis + 1;
    return x;
}
/* 定义全局变量 */
void solve()
{
    int n, m;
    cin >> n >> m;
    tr[0].dis = 0; // 0为空节点
    // init
    F(n)
    {
        cin >> tr[i].val;
        tr[i].id = i, tr[i].ls = tr[i].rs = tr[i].dis = 0;
        fa[i] = i;
    }
    // main
    int op, x, y;
    while (m--)
    {
        cin >> op;
        if (op == 1)
        {
            cin >> x >> y;
            if (deleted[x] || deleted[y])
                continue;
            int fx = find(x), fy = find(y);
            if (fx != fy)
                fa[fx] = fa[fy] = merge(fx, fy); // 合并堆 + 合并并查集
        }
        else
        {
            cin >> x;
            if (deleted[x])
            {
                cout << -1 << endl;
                continue;
            }
            int fx = find(x);
            cout << tr[fx].val << endl;
            deleted[fx] = true;
            fa[fx] = fa[tr[fx].ls] = fa[tr[fx].rs] = merge(tr[fx].ls, tr[fx].rs);
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}