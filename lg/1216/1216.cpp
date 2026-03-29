#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int r, f[1005][1005];
ll ans;
/* 定义全局变量 */
void init()
{
    cin >> r;
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= i; j++)
        {
            cin >> f[i][j];
            f[i][j] += max(f[i - 1][j], f[i - 1][j - 1]);
        }
}

int main(int argc, char **argv)
{
    init();
    for (int i = 1; i <= r; i++)
        if (ans < f[r][i])
            ans = f[r][i];
    cout << ans << endl;
    return 0;
}