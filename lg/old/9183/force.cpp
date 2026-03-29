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
int n, pos[30], cnt, ans_b, ans_e;
bool cho[30], bat[30];
string a;
/* 定义全局变量 */

void init()
{
    cin >> n;
    cin >> a;
    F3(i, 0, n - 1)
    if (a[i] == 'F')
        pos[++cnt] = i; // pos[1~cnt]存第i个F的出现位置
}

int main(int argc, char *argv[])
{
    init();
    // do
    // { // cho[i]=0 -> a[pos[i]]='E'   1-> B
    //     ans_b = ans_e = 0;
    //     F3(i, 1, cnt)
    //     if (cho[i])
    //         a[pos[i]] = 'E';
    //     else
    //         a[pos[i]] = 'B';
    //     ////////////////////
    //     F3(i, 0, n - 2)
    //     if (a[i] == a[i + 1])
    //         if (a[i] == 'B')
    //             ans_b++;
    //         else
    //             ans_e++;
    //     bat[ans_b] = 1;
    //     bat[ans_e] = 1;
    // } while (next_permutation(cho + 1, cho + 1 + cnt));

    for (int i = 0; i < (1 << cnt); i++)
    {
        F3(j, 1, cnt)
        {
            if ((1 << (j - 1)) & i)
                a[pos[i]] = 'E';
            else
                a[pos[i]] = 'B';
        }
            F3(i, 0, n - 2)
        if (a[i] == a[i + 1])
            if (a[i] == 'B')
                ans_b++;
            else
                ans_e++;
        bat[ans_b] = 1;
        bat[ans_e] = 1;
    }
    F3(i, 1, 29)
    if (bat[i])
        cout << i << endl;
    return 0;
}