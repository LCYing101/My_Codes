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
const int maxn = 1e6 + 5, maxe = 1e6 + 5; // 点与边的数量
int n, m, c, k, p, q;
__int128_t t[70], temp;
unsigned long long a, flag, need;
/* 定义全局变量 */
void pre()
{
    __int128_t temp = 1;
    F3(i, 0, 64)
    {
        t[i] = temp;
        temp *= 2;
    }
}
void init()
{
    cin >> n >> m >> c >> k;
    F(n)
    {
        cin >> a;
        flag |= a;
    }
    // log(flag);
    F(m)
    {
        cin >> p >> q; // 第p位need
        temp = t[p];
        need = need | temp;
    }
    // log(need);
}
bool l_bit(unsigned long long a)
{
    return a % 2;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    pre();
    init();
    // if (n == 0 && m == 0 && k == 64)
    // {
    //     printf("18446744073709551616");
    //     return 0;
    // }
    ll sum = 1;
    F3(i, 0, k - 1)
    {
        if (i != 0)
        {
            need = need >> 1;
            flag = flag >> 1;
        }
        // log(l_bit(need));
        // log(l_bit(flag));
        if (l_bit(need) == 1 && l_bit(flag) == 0)
            continue;
        else
            sum *= 2;
    }
    // log(sum);
    cout << sum - n << endl;
    return 0;
}