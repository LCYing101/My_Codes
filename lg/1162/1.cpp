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
const int maxn = 2e5 + 5;
bool flag[35][35], bd[35][35];
int m[35][35], n;
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
/* 定义全局变量 */
void bfs(int i, int j)
{
    if (flag[i][j] || m[i][j] == 1) return;
    queue<P> q;
    q.push(make_pair(i, j));
    while (!q.empty())
    {
        int qx = q.front().first, qy = q.front().second;
        q.pop();
        bd[qx][qy] = 1;
        if (flag[qx][qy]) continue;
        flag[qx][qy] = 1;
        F3(k, 0, 3)
        {
            int cx = qx + dx[k], cy = qy + dy[k];
            if (!(cx > 0 && cx <= n && cy > 0 && cy <= n)) continue;
            if (m[cx][cy] == 0) q.push(make_pair(cx, cy));
        }
    }
}
void solve()
{
    cin >> n;
    F3(i, 1, n)
        F3(j, 1, n)
            cin >> m[i][j];
    F(n)
    bfs(i, 1), bfs(i, n), bfs(1, i), bfs(n, i);
    F(n)
    {
        F3(j, 1, n)
        cout << (!bd[i][j] && !m[i][j] ? 2 : m[i][j]) << " ";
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