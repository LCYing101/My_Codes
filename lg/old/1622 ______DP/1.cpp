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
const int maxn = 1e6 + 5, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
int n, m, a[1005], f[1005][1005];
/* 定义全局变量 */
void init()
{
    cin >> n >> m;
    F(m) cin >> a[i];
    a[0] = 0;
    a[m + 1] = n + 1;
}
int main(int argc, char *argv[])
{
    init();
    memset(f, 0x7f, sizeof(f));
    F3(i, 0, m + 1)
    f[i][i + 1] = 0;
    for (int len = 2; len <= m + 1; len++)
    {
        for (int i = 0; i + len <= m + 1; i++)
        {
            int j = i + len;
            for (int k = i + 1; k < j; k++)
                f[i][j] = min(f[i][j], f[i][k] + f[k][j]);
            f[i][j] += a[j] - a[i] - 2;
        }
    }
    cout << f[0][m + 1] << endl;
    return 0;
}