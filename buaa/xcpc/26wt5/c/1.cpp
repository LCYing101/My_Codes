#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 500 + 5;
int p[maxn], n, f[maxn][maxn];
int dx[] = {0, -1, 1, 0}, dy[] = {-1, 0, 0, 1};
/* 定义全局变量 */
void dfs(int i)
{
    if (i == n)
        return;
    int tx, ty;
    F3(j, 1, n)
    {
        if (f[j + i][j] == i + 1)
        {
            tx = j + i, ty = j;
            break;
        }
    }
    for (int j = 1; j < ty; j++)
        f[i + j + 1][j] = f[i + j][j];
    for (int j = ty + 1; j <= n - i; j++)
        f[i + j][j - 1] = f[i + j][j];
    dfs(i + 1);
}
void solve()
{
    cin >> n;
    F(n) cin >> f[i][i];
    dfs(0);
    F3(i, 1, n)
    {
        F3(j, 1, i)
        cout << f[i][j] << ' ';
        cout << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}