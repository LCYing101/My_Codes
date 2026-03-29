#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int n, t[12][12], f[12][12][12][12];
/* 定义全局变量 */
void init()
{
    int a, b, c;
    cin >> n;
    while (1)
    {
        cin >> a >> b >> c;
        if (a == 0 && b == 0 && c == 0)
            return;
        else
            t[a][b] = c;
    }
}
int dfs(int x, int y, int x1, int y1)
{
    if (f[x][y][x1][y1] != -1)
        return f[x][y][x1][y1];
    if (x == n && y == n && x1 == n && y1 == n)
        return 0;
    int maxn = 0;
    // case1 右 右
    if (x < n && x1 < n)
        maxn = max(dfs(x + 1, y, x1 + 1, y1) + t[x + 1][y] + t[x1 + 1][y1] * !(x == x1 && y == y1), maxn);
    if (y < n && y1 < n)
        maxn = max(dfs(x, y + 1, x1, y1 + 1) + t[x][y + 1] + t[x1][y1 + 1] * !(x == x1 && y == y1), maxn);
    if (y < n && x1 < n)
        maxn = max(dfs(x, y + 1, x1 + 1, y1) + t[x][y + 1] + t[x1 + 1][y1] * !(x == x1 + 1, y + 1 == y1), maxn);
    if (x < n && y1 < n)
        maxn = max(dfs(x + 1, y, x1, y1 + 1) + t[x + 1][y] + t[x1][y1 + 1] * !(x + 1 == x1 && y == y1 + 1), maxn);
            f[x][y][x1][y1] = maxn;
    return maxn;
}
int main(int argc, char **argv)
{
    init();
    memset(f, -1, sizeof(f));
    cout << dfs(1, 1, 1, 1) + t[1][1] << endl;
    return 0;
}