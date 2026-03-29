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
int n, a[100005];
ll sum, top, low = 0;
/* 定义全局变量 */
bool up = 1, spe = 0;
void init()
{
    cin >> n;
    F3(i,1,n) cin>>a[i];
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F3(i, 1, n)
    {
        if (up && a[i] >= a[i - 1])
            top = a[i];
        else if (!up && a[i] > a[i - 1])
        {
            spe=0;
            top = a[i];
            low = a[i - 1];
            up = 1;
        }
        else if (up && a[i] < a[i - 1])
        {
            spe=1;
            sum += top - low;
            up = 0;
            low = a[i];
        }
        else if (!up && a[i] <= a[i - 1])
        {
            low = a[i];
        }
    }
    if (!spe)
        sum += top - low;
    cout << sum << endl;
    return 0;
}