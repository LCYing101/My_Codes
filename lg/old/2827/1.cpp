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
int n, m, q, u, v, t, a[1405], cnt = 1;
queue<int> q1, q2, q3;
/* 定义全局变量 */

void init()
{
    cin >> n >> m >> q >> u >> v >> t;
    F(n) cin >> a[i];
}
bool cmp(int a, int b)
{
    return a > b;
}
void pop(int _max)
{
    if (_max == q1.front())
        q1.pop();
    else if (_max == q2.front())
        q2.pop();
    else
        q3.pop();
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    init();
    sort(a + 1, a + n + 1, cmp);
    F(n) { q1.push(a[i]); }

    long long flag = 0;
    F3(i, 1, m)
    {
        log(i);
        int _max, pa1, pa2;
        int m1=q1.front(),m2=q2.front(),m3=q3.front();
        _max=max({m1,m2,m3});
        pop(_max);
        _max+=flag;
        pa1 = _max * u / v;
        pa2 = _max - pa1;
        log(_max);
        log(pa1);
        log(pa2);
        pa1 -= q + flag;
        pa2 -= q + flag;
        q2.push(pa1);
        q3.push(pa2);
        // if (i % t == 0)
        //     cout << _max << " ";
        flag += q;
    }
    cout << endl;
    while (!q1.empty())
    {
        a[cnt++] = q1.front() + flag;
        q1.pop();
    }
    while (!q2.empty())
    {
        a[cnt++] = q2.front() + flag;
        q2.pop();
    }
    while (!q3.empty())
    {
        a[cnt++] = q3.front() + flag;
        q3.pop();
    }
    sort(a + 1, a + cnt, cmp);
    F3(i, 1, cnt - 1)
    cout << a[i] << " ";
    cout << endl;
    return 0;
}