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
const int maxn = 2e5 + 5;
/* 定义全局变量 */
struct edge
{
    int u, v, w;
} e[maxn];
int n, m, k, fa[maxn], ans;
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
bool cmp(edge a, edge b) { return a.w < b.w; }
void solve()
{
    cin >> n >> m >> k;
    if (k > n)
    {
        cout << "No Answer" << endl;
        return;
    }
    else if (k == n)
    {
        cout << 0 << endl;
        return;
    }
    F(n)
    fa[i] = i;
    F(m) cin >> e[i].u >> e[i].v >> e[i].w;
    sort(e + 1, e + m + 1, cmp);
    int cnt = 0;
    F3(i, 1, m)
    {
        int fu = find(e[i].u), fv = find(e[i].v);
        if (fu == fv)
            continue;
        ans += e[i].w;
        fa[fu] = fv;
        if (++cnt == n - k)
            break;
    }
    if (cnt == n - k)
        cout << ans << endl;
    else
        cout << "No Answer" << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}