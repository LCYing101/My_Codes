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
const int maxn = 2e4 + 5, maxm = 1e5 + 5;
/* 定义全局变量 */
struct edge
{
    int u, v, w;
} e[maxm];
bool cmp(edge a, edge b)
{
    return a.w > b.w;
}
struct UnionFindSet
{
    int fa[2 * maxn];
    int find(int a)
    {
        if (fa[a] == a)
            return a;
        return fa[a] = find(fa[a]); // 优化
    }
    void merge(int a, int b) { fa[find(a)] = find(b); }
} ufs;
void solve()
{
    int n, m;
    cin >> n >> m;
    F(m)
    {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }
    F(2 * maxn - 1)
    ufs.fa[i] = i;
    sort(e + 1, e + m + 1, cmp);
    F3(i, 1, m)
    {
        const int &u = e[i].u, &v = e[i].v, &w = e[i].w;
        ufs.merge(u, v + n), ufs.merge(v, u + n);
        if (ufs.find(u) == ufs.find(u+ n) || ufs.find(v) == ufs.find(v + n))
        {
            cout << w << endl;
            return;
        }
    }
    cout << 0 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}