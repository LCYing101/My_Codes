#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 405;
int n, m, x, y;
int mp[maxn][maxn], dx[] = {1, 2, 1, 2, -1, -2, -1, -2}, dy[] = {2, 1, -2, -1, 2, 1, -2, -1};
int cnt[maxn][maxn];
/* 定义全局变量 */
void bfs()
{
    cnt[x][y] = 0;
    queue<P> q;
    q.push(make_pair(x, y));
    while (!q.empty())
    {
        int qx = q.front().first, qy = q.front().second;
        q.pop();
        // if (cnt[qx][qy] != -1)
        //     continue;
        F3(i, 0, 7)
        {
            int cx = qx + dx[i], cy = qy + dy[i];
            if (!(cx > 0 && cx <= n && cy > 0 && cy <= m) || cnt[cx][cy] != -1)
                continue;
            cnt[cx][cy] = cnt[qx][qy] + 1;
            q.push(make_pair(cx, cy));
        }
    }
}
void solve()
{
    memset(cnt, -1, sizeof(cnt));
    cin >> n >> m >> x >> y;
    bfs();
    F3(i, 1, n)
    {
        F3(j, 1, m)
        {
            cout << cnt[i][j] << " ";
        }
        cout << endl;
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}