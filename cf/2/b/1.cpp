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

const int maxn = 1e3 + 5;
int dp[maxn][maxn][2], a[maxn][maxn];
char pre[maxn][maxn][2];
/* 定义全局变量 */
int cnt_2(int num)
{
    if(!num) return INF;
    int cnt = 0;
    while (num % 2 == 0 && num > 0)
        cnt++, num /= 2;
    return cnt;
}
int cnt_5(int num)
{
    if(!num) return INF;
    int cnt = 0;
    while (num % 5 == 0 && num > 0)
        cnt++, num /= 5;
    return cnt;
}
void solve()
{
    int n,pos_x,pos_y;
    bool flag_zero = 0;
    cin >> n;
    F3(i, 1, n)
    F3(j, 1, n)
    {
        cin >> a[i][j];
        if (!a[i][j])
            flag_zero = 1,pos_x=i,pos_y=j;
    }
    memset(dp, 0x3f, sizeof dp);
    dp[1][1][0] = cnt_2(a[1][1]), dp[1][1][1] = cnt_5(a[1][1]);
    F3(i, 1, n)
    {
        F3(j, 1, n)
        {
            if (i > 1)
            {
                if (dp[i - 1][j][0] + cnt_2(a[i][j]) < dp[i][j][0])
                    dp[i][j][0] = dp[i - 1][j][0] + cnt_2(a[i][j]),
                    pre[i][j][0] = 'U';
                if (dp[i - 1][j][1] + cnt_5(a[i][j]) < dp[i][j][1])
                    dp[i][j][1] = dp[i - 1][j][1] + cnt_5(a[i][j]),
                    pre[i][j][1] = 'U';
            }
            if (j > 1)
            {
                if (dp[i][j - 1][0] + cnt_2(a[i][j]) < dp[i][j][0])
                    dp[i][j][0] = dp[i][j - 1][0] + cnt_2(a[i][j]),
                    pre[i][j][0] = 'L';
                if (dp[i][j - 1][1] + cnt_5(a[i][j]) < dp[i][j][1])
                    dp[i][j][1] = dp[i][j - 1][1] + cnt_5(a[i][j]),
                    pre[i][j][1] = 'L';
            }
        }
    }
    int _anscnt = min(dp[n][n][0], dp[n][n][1]);
    if(_anscnt>1 && flag_zero){
        // _anscnt 可能受0影响 如果有0 找的一条路径答案是0其实是1的可能？
        //所以不应该让0成为路径中的点 函数中特判
        cout << 1 << endl;
        F(pos_x-1) cout << 'D';
        F(pos_y-1) cout << 'R';
        F(n-pos_x) cout << 'D';
        F(n-pos_y) cout << 'R';
        cout << endl;
        return;
    }
    cout << _anscnt << endl;
    int k = (dp[n][n][0] > dp[n][n][1]);
    int dx = n, dy = n;
    vector<char> ans;
    while (dx != 1 || dy != 1)
    {
        if (pre[dx][dy][k] == 'L')
        {
            ans.emplace_back('R');
            dy--;
        }
        else
        {
            ans.emplace_back('D');
            dx--;
        }
    }
    rof(i, ans.size() - 1, 0)
            cout
        << ans[i];
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}