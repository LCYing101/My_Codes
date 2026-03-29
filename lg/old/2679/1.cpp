#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 500, maxm = 50, maxe = 1e6 + 5; // 点与边的数量
const long long _mod = 1000000007;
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
char a[maxn + 5], b[maxm + 5];
int n, m, k;
long long f[maxn + 1][maxm + 1][maxm+1];
long long sum[maxn + 1][maxm + 1];
void init()
{
    cin >> n >> m >> k;
    F(n) cin >> a[i];
    F(m) cin >> b[i];
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();

    F3(i, 0, n)
    f[i][0][0] = 1;
    F3(i, 1, n)
    F3(j, 1, m)
    F3(kk, 1, k)
    {
        long long temp = f[i-1][j][kk];

        if (a[i] == b[j])
            sum[i][j] = sum[i - 1][j - 1] + f[i - 1][j - 1][kk];
        else
            sum[i][j] = 0;
        sum[i][j] %= _mod;
        f[i][j][kk] = temp + sum[i][j];
    }

    cout << f[n][m][k] % _mod << endl;
    return 0;
}