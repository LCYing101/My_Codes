#include <bits/stdc++.h>
using namespace std;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
/////////////// log,调试用
#define __LOG_INFO__ "[" \
                         << "Ln " << __LINE__ << "]: "
#ifdef DEBUG
#define log(...)               \
    std::cout << __LOG_INFO__; \
    __debug_with_arg_name(std::cout, #__VA_ARGS__, __VA_ARGS__)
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
const int maxn = 2e6 + 5, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
int l, s, t, m, f[maxn], st[105], between[105];
bool _map[maxn];
/* 定义全局变量 */
void init()
{
    cin >> l >> s >> t >> m;
    F(m)
    {
        cin >> st[i];
    }
    sort(st + 1, st + m + 1);
    F(m)
    {
        between[i] = st[i] - st[i - 1];
        if (between[i] > 100)
            between[i] = 100;
    }
    int crt = 0;
    F(m)
    {
        _map[crt + between[i]] = 1;
        crt += between[i];
        // log(crt);
    }
}
int main(int argc, char *argv[])
{
    init();
    for (int i = 1; i <= 20010; i++)
    {
        int _min = 0x7f7f7f7f;
        for (int j = i - t; j <= i - s; j++)
        {
            if (j < 0)
                continue;
            _min = min(f[j], _min);
        }
        f[i] = _map[i] + _min;
        log(i,f[i]);
    }
    int res = 0x7f7f7f7f;
    for (int i = 20000; i <= 20010; i++)
        res = min(res, f[i]);
    cout << res << endl;
    return 0;
}