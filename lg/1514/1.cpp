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

const int maxn = 500 + 5;
int n, m;
int L[maxn][maxn], R[maxn][maxn], mp[maxn][maxn];
bool vis[maxn][maxn];
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
/* 定义全局变量 */
void init()
{
    cin >> n >> m;
    F3(i, 1, n)
    F3(j, 1, m)
    cin >> mp[i][j], L[i][j] = INF;
    F3(i, 1, m)
    L[n][i] = R[n][i] = i;
}
void dfs(int x, int y)
{
    if (vis[x][y])
        return;
    vis[x][y] = 1;
    F3(i, 0, 3)
    {
        int cx = x + dx[i], cy = y + dy[i];
        if (cx < 1 || cx > n || cy < 1 || cy > m || mp[x][y] <= mp[cx][cy])
            continue;
        dfs(cx, cy);
        L[x][y] = min(L[x][y], L[cx][cy]);
        R[x][y] = max(R[x][y], R[cx][cy]);
    }
}
void solve()
{
    init();
    F3(i, 1, m)
    {
        if (!vis[1][i])
            dfs(1, i);
    }
    // check
    int ans = 0;
    F3(i, 1, m)
    {
        if (!vis[n][i])
            ans++;
    }
    if (ans)
    {
        cout << 0 << endl
             << ans << endl;
        return;
    }

    cout << 1 << endl;
    int crt_l = 1, crt_r = R[1][1];
    // 贪心 每次找最右边的区间
    while (crt_l <= m)
    {
        F3(i, 1, m)
        {
            if (L[1][i] <= crt_l)
                crt_r = max(crt_r, R[1][i]);
        }
        ans++;
        crt_l = crt_r + 1;
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}