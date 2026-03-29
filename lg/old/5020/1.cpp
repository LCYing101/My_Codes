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
int t;
int a[25][105];
bool all[25000];
/* 定义全局变量 */
struct system
{
    int n, s[105];
    void _sort()
    {
        sort(s + 1, s + n + 1);
    }
} s[21];
void init()
{
    cin >> t;
    F3(i, 1, t)
    {
        cin >> s[i].n;
        F3(j, 1, s[i].n)
        cin >> s[i].s[j];
        s[i]._sort();
    }
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F3(i, 1, t)
    {
        memset(all, 0, sizeof(all));
        all[0] = 1;
        if (s[i].s[1] == 1)
        {
            cout << "1" << endl;
            continue;
        }
        int cnt = 0;
        F3(j, 1, s[i].n)
        {
            int &crt = s[i].s[j];
            if (all[crt])
                continue;
            else
            {
                cnt++;
                F3(k, crt, 25000)
                all[k] = all[k] || all[k - crt];
            }
        }
        cout << cnt << endl;
    }
    return 0;
}