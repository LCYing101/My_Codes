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
const int maxn = 205, maxm = 4005, _mod = 998244353; // 点与边的数量
ll n, m, a[105][2005];
ll g[maxn][maxn] = {1}, sum[maxn], sum1, sum2, f[maxn][2 * maxn] = {1};
/* 定义全局变量 */

void init()
{
    cin >> n >> m;
    F(n)
    F3(j, 1, m)
    {
        cin >> a[i][j];
        sum[i] += a[i][j];
        sum[i] %= _mod;
    }
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(n)
    F3(j, 0, n)
    {
        g[i][j] = g[i - 1][j];
        if (j > 0)
            g[i][j] = (g[i][j] + g[i - 1][j - 1] * sum[i] % _mod) % _mod;
        // g[i][j] --> 前i行选j个的全部方案数
    }
    F3(i, 1, n)                     ////i,2,m???
    sum1 = (sum1 + g[n][i]) % _mod; // sum1 --> 全部方案数
    ///////////////////
    for (int im = 1; im <= m; im++)
    {
        memset(f, 0, sizeof(f));
        f[0][n] = 1;
        for (int in = 1; in <= n; in++)
            for (int j = n - in; j <= n + in; j++)
                f[in][j] = (f[in - 1][j] + f[in - 1][j - 1] * a[in][im] % _mod + f[in - 1][j + 1] * (sum[in] - a[in][im])) % _mod;

        for (int i = 1; i <= n; i++)
            sum2 = (sum2 + f[n][n + i]) % _mod;
    }
    cout << (ll)(sum1 - sum2 + _mod) % _mod << endl;
    return 0;
}