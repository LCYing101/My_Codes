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
const int maxn = 5 * 1e5 + 5, maxe = 1e6 + 5; // 点与边的数量
int n, fa[maxn];
bool kh[maxn], easy = 1;
ll sum[maxn], ans = 1;
stack<bool> s;
/* 定义全局变量 */

void init()
{
    cin >> n;
    char t1;
    F(n)
    {
        cin >> t1;
        kh[i] = (t1 == '('); // ( 1  ) 0
    }
    F3(i, 2, n)
    {
        cin >> fa[i];
        if (fa[i] != i - 1)
            easy = 0;
    }
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    if (easy)
    {
        int l_cnt = 0, p_cnt = 0; // p_cnt并列子串
        int combo=0;
        bool m = 0;               // m=1前面左括号不缺 m=0需要右括号0
        // 扫一遍O(n)求括号数
        F3(i, 1, n)
        {
            if (m && kh[i] == 0)
            { // 全部清零
                l_cnt = 0;
                p_cnt = 0;
                continue;
            } // 不存在无意义子串在前面,一定是左括号不缺或缺两种状态
            //
            if (s.empty())
            {
                if (kh[i])
                {
                    // s.push(1);
                    l_cnt = 1;
                    m = 0;
                }
                continue;
            }
            if (kh[i])
            {
                l_cnt++;
                continue;
            }
            else if (kh[i] == 0 && m == 0)
            {
                sum[i]++;
                l_cnt--;
                if (l_cnt == 0)
                {
                    sum[i] += p_cnt++;
                    m = 1;
                }
            }
        }

        F3(i, 1, n)
        ans ^= i * sum[i];
    }
    else
    {
    }
    cout << ans << endl;
    return 0;
}