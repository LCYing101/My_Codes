#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
int m, n, a[70][70], dp[200][70][70];
/* 定义全局变量 */
void init()
{
    cin >> m >> n;
    F3(i, 1, m)
    F3(j, 1, n)
    cin >> a[i][j];
}
void solve()
{
    F3(i, 3, m + n - 1)
    {
        F3(j, 1, i - 1)
        {
            if (j > n || i - j > m)
                continue;
            F3(k, j + 1, i - 1)
            {
                if (i - k > m || k > n)
                    continue;
                dp[i][j][k] = max(max(dp[i - 1][j][k], dp[i - 1][j - 1][k]), max(dp[i - 1][j][k - 1], dp[i - 1][j - 1][k - 1])) + a[i - j][j] + a[i - k][k];
                // cout << i << " " << j << " " << k << " = " << dp[i][j][k] << endl;
            }
        }
    }
    cout << dp[n + m - 1][n - 1][n] << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    solve();
    return 0;
}