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
int n, drgn[15], ans, a[maxn];
/* 定义全局变量 */
struct Node
{
    int l, r;
} num[maxn];
void init()
{
    cin >> n;
    F(n)
    {
        cin >> a[i];
        num[i].r = a[i] % 10;
        while (a[i] / 10 != 0)
            a[i] /= 10;
        num[i].l = a[i];
    }
}

int main(int argc, char *argv[])
{
    init();
    F(n)
    {
        int l = num[i].l, r = num[i].r;
        log(l, r);
        if (drgn[r] < drgn[l] + 1)
            drgn[r] = drgn[l] + 1;
    }
    F3(i, 0, 9)
    ans = max(ans, drgn[i]);
        cout << n - ans << endl;
    return 0;
}