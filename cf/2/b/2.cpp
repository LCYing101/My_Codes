#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1005;

int n, m[maxn][maxn], dp[maxn][maxn];
char pt[maxn][maxn],ans[maxn][maxn];
int dx[] = {-1, 0}, dy[] = {0, -1};
/* 定义全局变量 */
int cnt_z(int num)
{
    if (num == 0)
        return INF;
    int cnt = 0;
    while (num % 10 == 0)
    {
        cnt++;
        num /= 10;
    }
    return cnt;
}
void solve()
{
    //为什么假 因为考虑相乘时生成的10 转化为考虑2 5的质因子数量问题 贡献可叠加？
    cin >> n;
    F3(i, 1, n)
    F3(j, 1, n)
    cin >> m[i][j];
    dp[1][1] = m[1][1];
    F3(i, 1, n)
    F3(j, 1, n)
    {
        F3(k, 0, 1)
        {
            int di = i + dx[k], dj = j + dy[k];
            if (di < 1 || dj < 1)
                continue;
            if (cnt_z(dp[i][j]) > cnt_z(dp[di][dj] * m[i][j]))
            {
                dp[i][j] = dp[di][dj] * m[i][j],
                pt[i][j] = (k == 0 ? 'U' : 'L');
            }
        }
    }
    cout << cnt_z(dp[n][n]) << endl;
    int x = n,y = n;
    while(pt[x][y] == 'U' || pt[x][y] == 'L'){
        if(pt[x][y] == 'U'){
            ans[--x][y] = 'D';
        }
        else ans[x][--y] = 'R';
    }
    x = 1,y = 1;
    while(x < n || y < n){
        cout << ans[x][y];
        if(ans[x][y] == 'D')x++;
        else y++;
    }
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}