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
deque<int> l, r;
char ans[2 * maxn];
bool start_L()
{
    int flg;
    F3(i, 2, 2 * n)
    if (a[i] == a[1])
    {
        flg = i;
        break;
    } // 找同位
    F3(i, 2, flg)
    l.push_back(a[i]);
    // L入栈
    l.pop_back(); // 防止语法错误
    for (int i = 2 * n; i >= flg; i--)
        r.push_back(a[i]);
    // R入栈
    r.pop_back();

    ans[1] = ans[2 * n] = 'L';
    int cnt = 1;
    while (!l.empty() || !r.empty())
    {
        cnt++;
        if (cnt > n)
            break;
        if (l.empty())
        {
            if (r.front() == r.back())
            {
                ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'R';
                r.pop_back();
                r.pop_front();
            }
            else
                return 0;
            continue;
        }
        else if (r.empty())
        {
            if (l.front() == l.back())
            {
                ans[cnt] = ans[2 * n + 1 - cnt] = 'L';
                l.pop_back();
                l.pop_front();
            }
            else
                return 0;
            continue;
        }
        if (l.front() == l.back())
        {
            ans[cnt] = ans[2 * n + 1 - cnt] = 'L';
            l.pop_back();
            l.pop_front();
        }
        else if (l.front() == r.back())
        {
            ans[cnt] = 'L', ans[2 * n + 1 - cnt] = 'R';
            l.pop_front();
            r.pop_back();
        }
        else if (r.front() == l.back())
        {
            ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'L';
            l.pop_back();
            r.pop_front();
        }
        else if (r.front() == r.back())
        {
            ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'R';
            r.pop_back();
            r.pop_front();
        }
        else
            return 0;
    }
    return 1;
}
bool start_R()
{
    int flg;
    F3(i, 1, 2 * n)
    if (a[i] == a[2 * n])
    {
        flg = i;
        break;
    } // 找同位
    F3(i, 1, flg)
    {
        l.push_back(a[i]);
    }             // L入栈
    l.pop_back(); // 防止语法错误
    for (int i = 2 * n - 1; i >= flg; i--)
    {
        r.push_back(a[i]);
    } // R入栈
    r.pop_back();
    ans[1] = 'R', ans[2 * n] = 'L';
    int cnt = 1;
    while ((!l.empty() || !r.empty()))
    {
        ++cnt;
        if (cnt > n)
            break;
        if (l.empty())
        {
            if (r.front() == r.back())
            {
                ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'R';
                r.pop_back();
                r.pop_front();
            }
            else
                return 0;
            continue;
        }
        else if (r.empty())
        {
            if (l.front() == l.back())
            {
                ans[cnt] = ans[2 * n + 1 - cnt] = 'L';
                l.pop_back();
                l.pop_front();
            }
            else
                return 0;
            continue;
        }
        ///////////
        if (l.front() == l.back())
        {
            ans[cnt] = ans[2 * n + 1 - cnt] = 'L';
            l.pop_back();
            l.pop_front();
        }
        else if (l.front() == r.back())
        {
            ans[cnt] = 'L', ans[2 * n + 1 - cnt] = 'R';
            l.pop_front();
            r.pop_back();
        }
        else if (r.front() == l.back())
        {
            ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'L';
            l.pop_back();
            r.pop_front();
        }
        else if (r.front() == r.back())
        {
            ans[cnt] = 'R', ans[2 * n + 1 - cnt] = 'R';
            r.pop_back();
            r.pop_front();
        }
        else
            return 0;
    }
    return 1;
}
void solve()
{
    while (t--)
    {
        cin >> n;
        l.clear();
        r.clear();
        F(2 * n)
        cin >> a[i];
        if (start_L())
        {
            F(2 * n)
            cout << ans[i];
            cout<<endl;
        }
        else if (start_R())
        {
            F(2 * n)
            cout << ans[i];
            cout << endl;
        }
        else
            cout << "-1" << endl;
    }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> t;
    solve();
    return 0;
}