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
const int maxn = 1e5 + 5, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
ll n, a[maxn], _bit[25], power[25] = {1}, ans;
int cnt;
/* 定义全局变量 */

void init()
{
    cin >> n;
    F(n)
    {
        cin >> a[i];
        a[i] ^= a[i - 1];
    }
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(23)
    power[i] = power[i - 1] * 2;
    for (int i = 1; i <= n; i++)
    {
        cnt = 1;
        while (a[i] != 0)
        {
            if (a[i] & 1)
                _bit[cnt]++; // 第cnt位有多少1
            a[i] = a[i] >> 1;
            cnt++;
        }
    }
    F(22)
    ans += _bit[i] * (n - _bit[i] + 1) * power[i - 1];
    cout << ans << endl;
    return 0;
}