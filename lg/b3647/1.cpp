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
int f[305][305];
/* 定义全局变量 */
void solve()
{
    int n, m, u, v,w;
    cin >> n >> m;
    F3(i, 1, n)
    F3(j, 1, n)
        f[i][j] = i == j ? 0 : 0x7f7f7f7f7f7f7f;
    F(m)
    {
        cin >> u >> v;
        cin >> w;
        f[u][v] = min(f[u][v],w),
        f[v][u] = min(f[v][u],w);
    }

    F3(k, 1, n)
    F3(i, 1, n)
    F3(j, 1, n)
    f[i][j] = min(f[i][j], f[i][k] + f[k][j]);

    F3(i, 1, n)
    {
        F3(j, 1, n)
        {
            cout << f[i][j] << ' ';
        }
        cout << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}