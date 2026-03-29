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
const int maxn = 5 * 1e5 + 5, maxe = 1e6 + 5, _mod = 998244353; // 点与边的数量
int t, n, a[2 * maxn];
/* 定义全局变量 */
deque<int> L[105], R[105];
stack<int> s[105];
queue<char> ans[105];
void init()
{
    cin >> t;
}
void pre(int i)
{
    while (!L[i].empty())
        L[i].pop_front();
    while (!R[i].empty())
        R[i].pop_front();
    while (!ans[i].empty())
        ans[i].pop();
}
bool deal_L(int i)
{
    int cnt = 2;
    while (a[cnt] != a[1])
    {
        L[i].push_back(a[cnt]);
        log(a[cnt]);
        cnt++;
    }
    cnt++; // 不读第一个数
    while (cnt <= 2 * n)
    {
        R[i].push_front(a[cnt]);
        log(a[cnt]);
        cnt++;
    }
    ///////读入结束
    F(n)
    {
        int ltop, rtop, lback, rback;
        if (!L[i].empty())
            ltop = L[i].front(), lback = L[i].back();
        else
            ltop = -1, lback = -2;
        if (!R[i].empty())
            rtop = R[i].front(), rback = R[i].back();
        else
            rtop = -3, rback = -4;
        if (ltop == rtop || ltop == lback || ltop == rback || lback == rback)
        {
            s[i].push(L[i].front());
            ans[i].push('L');
            L[i].pop_front();
        }
        else if (lback == rtop || rback == rtop)
        {
            s[i].push(R[i].front());
            ans[i].push('R');
            R[i].pop_front();
        }
        else
            return 0;
    }
    while (!ans[i].empty())
    {
        cout << ans[i].front();
        ans[i].pop();
    }
    while (!s[i].empty())
    {
        int s_top = s[i].top();
        if (L[i].front() == s_top)
        {
            cout << "L";
            L[i].pop_front();
        }
        else if (R[i].front() == s_top)
        {
            cout << "R";
            R[i].pop_front();
        }
        s[i].pop();
    }
    return 1;
}
bool deal_R(int i)
{
    pre(i);
    int cnt = 1;
    while (a[cnt] != a[2 * n])
    {
        L[i].push_back(a[cnt]);
        cnt++;
    }
    cnt++; // 不读第一个数的第二位置
    while (cnt < 2 * n)
    {
        R[i].push_front(a[cnt]);
        cnt++;
    }
    /////////////
    F(n)
    {
        int ltop, rtop, lback, rback;
        if (!L[i].empty())
            ltop = L[i].front(), lback = L[i].back();
        else
            ltop = -1, lback = -2;
        if (!R[i].empty())
            rtop = R[i].front(), rback = R[i].back();
        else
            rtop = -3, rback = -4;
        if (ltop == rtop || ltop == lback || ltop == rback || lback == rback)
        {
            s[i].push(L[i].front());
            ans[i].push('L');
            L[i].pop_front();
        }
        else if (lback == rtop || rback == rtop)
        {
            s[i].push(R[i].front());
            ans[i].push('R');
            R[i].pop_front();
        }
        else
            return 0;
    }
    while (!ans[i].empty())
    {
        cout << ans[i].front();
        ans[i].pop();
    }
    while (!s[i].empty())
    {
        int &s_top = s[i].top();
        if (L[i].front() == s_top)
        {
            cout << "L";
            L[i].pop_front();
        }
        else if (R[i].front() == s_top)
        {
            cout << "R";
            R[i].pop_front();
        }
        s[i].pop();
    }
    return 1;
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(t)
    {
        memset(a, 0, sizeof(a));
        cin >> n;
        F(2 * n)
        cin >> a[i];
        if (!deal_L(i) && !deal_R(i))
            cout << "-1" << endl;
    }
    return 0;
}