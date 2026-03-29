#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
ll n, m, a[100];
__int128 ans, f[100][100], sum[100];
/* 定义全局变量 */
// ll dp(int i, int j)
// {
//     if (i == j)
//         return a[i];
//     else
//         return f[i][j] = 2 * max(dp(i + 1, j) + a[i],
//                                  dp(i, j - 1) + a[j]);
// }
void print(__int128 num)
{
    if (num > 9)
    {
        print(num / 10);
    }
    putchar(num % 10 + '0');
}
int main(int argc, char **argv)
{
    cin >> n >> m;
    F(n)
    {
        memset(f, 0, sizeof(f));
        F3(j, 1, m)
        cin >> a[j];
        for (int len = 1; len <= m; ++len)
            for (int l = 1, r = l + len - 1; r <= m; ++l, ++r)
                f[l][r] = max(f[l + 1][r] + a[l], f[l][r - 1] + a[r]) * 2;
        sum[i] = f[1][m];
    }
    F(n)
    ans += sum[i];
    print(ans);
    cout << endl;
    return 0;
}