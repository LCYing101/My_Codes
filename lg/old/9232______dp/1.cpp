#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

/////////////// log,调试用
#define __LOG_INFO__ "[" \
                         << "Ln " << __LINE__ << "]: "

#ifdef DEBUG
#define log(...)               \
    std::cerr << __LOG_INFO__; \
    __debug_with_arg_name(std::cerr, #__VA_ARGS__, __VA_ARGS__)
#else
#define log(...)
#endif

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1)
{

    O << args_str << "=" << arg1 << '\n';
}

template <typename T1, typename... T2>
void __debug_with_arg_name(std::ostream &O, std::string args_str, T1 &&arg1, T2 &&...args)
{
    auto p1 = args_str.find_first_of(",");
    O << args_str.substr(0, p1) << "=" << arg1 << ',';
    __debug_with_arg_name(O, args_str.substr(p1 + 1), std::forward<T2>(args)...);
}
///////////////////////
const int maxn = 5010, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
bool dp[maxn][maxn];
ll ans, n;
string s;
/* 定义全局变量 */
void pre()
{
    for (int i = 0; i < n - 1; i++)
        if (s[i] > s[i + 1])
            dp[i][i + 1] = 1;
}
void dpit()
{
    for (int i = 3; i <= n; i++) // 从3到n的长度 j & (k)j+i-1
        for (int j = 0; j + i - 1 <= n - 1; j++)
        {
            int k = j + i - 1;
            if (s[j] > s[k])
                dp[j][k] = 1;
            else if (s[j] == s[k])
                dp[j][k] = dp[j + 1][k - 1];
        }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> s;
    n=s.size();
    pre();
    dpit();
    // dp[0][n-1]=dp[1][n-2];
    F3(i, 0, n - 2)
    F3(j, i + 1, n - 1)
    {
        ans += dp[i][j];
        // if (dp[i][j])
        // {
        //     log(i, j);
        // }
    }
    cout << ans << endl;
    return 0;
}