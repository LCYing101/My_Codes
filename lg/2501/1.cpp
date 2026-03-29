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
ll n, a[maxn], tail[maxn], f[maxn];
ll dp[maxn], pre[maxn], suf[maxn]; // down_flag
vector<int> v[maxn];
/* 定义全局变量 */
int LIS()
{
    F3(i, 1, n + 1)
    { // 单调不减用upper_bound (如目前是2，有2 2 2 3 ,此时3对应的长度可由上一长度再接2 让tail小)
      // 严格单调递增用lower_bound 单调递减反转数组
        auto it = upper_bound(tail + 1, tail + tail[0] + 1, a[i]);
        if (it == tail + tail[0] + 1)
        {
            tail[++tail[0]] = a[i];
            f[i] = max(f[i], tail[0]);
            v[f[i]].push_back(i);
        }
        else
        {
            *it = a[i];
            f[i] = max(f[i], tail[0]);
            v[f[i]].push_back(i);
        }
    }
    return tail[0];
}
void init()
{
    memset(dp, 10, sizeof(dp));
    a[0] = -INF, a[n + 1] = INF;
    v[0].push_back(0);
    cin >> n;
    F(n)
    {
        cin >> a[i];
        a[i] -= i;
    }
}
void solve()
{
    cout << n - LIS() << endl;
    // q2:
    // v[n+1].push_back(n+1);
    dp[0] = 0;
    for (int i = 1; i <= n+1; ++i)
    {
        for (int j = 0, size = v[f[i] - 1].size(); j < size; ++j)
        {
            int from = v[f[i] - 1][j];
            {
                if (from > i || a[from] > a[i])
                    continue;               // 合法性判断
                pre[from] = suf[i - 1] = 0; // 注意边界
                for (int k = from + 1; k <= i - 1; ++k)
                {
                    pre[k] = pre[k - 1] + abs(a[k] - a[from]);
                }
                for (int k = i - 2; k >= from; --k)
                {
                    suf[k] = suf[k + 1] + abs(a[k + 1] - a[i]);
                }
                for (int k = from; k <= i - 1; ++k)
                { // g[from]转移
                    dp[i] = min(dp[i], dp[from] + pre[k] + suf[k]);
                }
            }
        }
        // cout << dfs(1) << endl;
        // F(df[1] - 1)
        // ans += abs(a[i] - a[df[1]]);
        // F3(i, df[tail[0]] + 1, n)
        // ans += abs(a[i] - a[df[tail[0]]]);
        // F3(i, 1, tail[0] - 1)
        // { // deal with a[df[i]+1]~a[df[i+1]-1]
        //     ll upper = 0, lower = 0;
        //     for (int j = df[i] + 1; j <= df[i + 1] - 1; j++)
        //         upper += abs(a[j] - a[df[i + 1]]), lower += abs(a[df[i]] - a[j]);
        //     ans += min(upper, lower);
        // }
    }
    // F(n) cout << dp[i] << endl;

    cout << dp[n] << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    solve();
    return 0;
}
// ll dfs(int i)
// { // 长度为i的LIS，进行DFS
//     // if (dp[i] != 0)
//         // return dp[i];
//     if(i == n+2) return ;
//     for (int num1 : v[i])
//     { // ___num2____num1
//         for (int num2 : v[i - 1])
//         {
//             if (num2 >= num1 || a[num2] > a[num1])
//                 continue;//a[num2+1]~a[num1-1]
//             //前缀和
//             f_sum[num2] = 0, l_sum[num2] = 0;
//             F3(j,num2+1,num1)
//             f_sum[j] = f_sum[j-1] + abs(a[j] - a[num2]),
//             l_sum[j] = l_sum[j-1] + abs(a[j] - a[num1]);
//             //枚举
//             F3(k,num2,num1-1)
//             dp[num1] = min(dp[num1] , dp[num2]+(f_sum[k]-f_sum[num2])+(l_sum[num1]-l_sum[k]));
//         }
//     }
//     dfs(i+1);
// }