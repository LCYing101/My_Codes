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
const int maxn = 1e3 + 5, maxm = 1e3 + 5, _mod = 998244353; // 点与边的数量
ll t, id, m, n, c, f;
ll qz_m[maxn][maxm], qz_n[maxn][maxm]; // qz_m横向前缀和 qz_n竖向
ll ansc, ansf;
char a[maxn][maxm];

void init()
{
    cin >> t >> id;
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    while (t--)
    {
        ansc = ansf = 0;
        memset(qz_m, -1, sizeof(qz_m));
        memset(qz_n, -1, sizeof(qz_n));
        cin >> n >> m >> c >> f;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                cin >> a[i][j];

        for (int i = 1; i <= n; i++)
            for (int j = m; j >= 1; j--)
                if (a[i][j] == '0')
                    qz_m[i][j] = qz_m[i][j + 1] + 1;

        for (int j = 1; j <= m; j++)
            for (int i = n; i >= 1; i--)
                if (a[i][j] == '0')
                    qz_n[i][j] = qz_n[i + 1][j] + 1;

        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                if (qz_m[i][j] <= 0)
                    continue;
                else if (qz_m[i + 1][j] >= 0)
                    for (int k = i + 2; k <= n; k++)
                    {
                        if (qz_m[k][j] < 0)
                            break;
                        if (qz_m[k][j] == 0)
                            continue;
                        ll temp = qz_m[i][j] * qz_m[k][j]; // newC
                        ansc = (ansc + temp) % _mod;
                        ansf = (ansf + qz_n[k][j] * temp) % _mod;
                    }
        cout << (c * ansc) % _mod << " " << (f * ansf) % _mod << endl;
    }
    return 0;
}