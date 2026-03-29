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
const int maxn = 1e5 + 5, maxc = 1e6 + 5, _mod = 998244353; // 点与边的数量
int n, a[maxn], m, temp, Q;
int t[maxn], p[maxn], v[maxn];
int flag_j[maxn], flag_c;
queue<int> q[1000];
/* 定义全局变量 */
void pre1()
{
    memset(a, 0, sizeof(a));
    memset(p, 0, sizeof(p));
    memset(v, 0, sizeof(v));
    memset(t, 0, sizeof(t));
    memset(flag_j, 0, sizeof(flag_j));
    flag_c = 0;
    while (!q[0].empty())
        q[0].pop();
}
void pre()
{
    pre1();
    F(n) cin >> a[i];
    cin >> m;
    F(m)
    {
        cin >> t[i];
        if (t[i] == 1)
        {
            cin >> p[i] >> v[i];
        }
        else if (t[i] == 2)
        {
            cin >> v[i];
        }
        else
        {
            cin >> v[i];
            p[i] = v[i];
            while (!q[i].empty())
                q[i].pop();
            while (p[i]--)
            {
                cin >> temp;
                q[i].push(temp);
            }
        }
    }
    cin >> Q;
    F(Q)
    {
        cin >> temp;
        q[0].push(temp);
    }
}
void deal(int cnt)
{
    while (!q[cnt].empty())
    {
        int top = q[cnt].front();
        if (t[top] == 1)
            flag_j[p[top]] += v[top];

        else if (t[top] == 2)
        {
            F(n)
            flag_j[top] *= v[top];
            flag_c += v[top];
        }
        else
            deal(top);
    }
}
int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> n;
    while (n--)
    {
        pre();
        deal(0);
        F(n)
        cout << (a[i] * flag_c + flag_j[i]) % _mod << endl;
    }
    return 0;
}