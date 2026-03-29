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
int n, m1, m2, f1[maxn], f2[maxn];
ll ans, sum2, sum1;
/* 定义全局变量 */
typedef pair<int, int> P;
P gn[maxn], gj[maxn];
priority_queue<int, vector<int>, greater<int>> q1_f, q2_f;
priority_queue<P, vector<P>, greater<P>> q1_m, q2_m;
void init()
{
    cin >> n >> m1 >> m2;
    F(m1)
    cin >> gn[i].first >> gn[i].second;
    F(m2)
    cin >> gj[i].first >> gj[i].second;
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    sort(gn + 1, gn + m1 + 1);
    sort(gj + 1, gj + m2 + 1);
    F3(i, 1, m1)
    {
        log(gn[i].first);
        log(gn[i].second);
        q1_f.push(i);
        // if(!q1_m.empty())
        // cout<< q1_m.top().first;
        while (!q1_m.empty() && q1_m.top().first < gn[i].first)
        // 结算已好廊桥
        {
            q1_f.push(q1_m.top().second); // m first放终止时间，second放廊桥
            q1_m.pop();
        }
        f1[q1_f.top()]++; // f1 廊桥i的使用次数
        log(q1_f.top());
        q1_m.push(make_pair(gn[i].second, q1_f.top()));
        q1_f.pop();
    }
    F3(i, 1, m2)
    {
        q2_f.push(i);
        while (!q2_m.empty() && q2_m.top().first < gj[i].first)
        {
            q2_f.push(q2_m.top().second); // first放终止时间，second放机场
            q2_m.pop();
        }
        f2[q2_f.top()]++;
        q2_m.push(make_pair(gj[i].second, q2_f.top()));
        q2_f.pop();
    }
    F(n)
    sum2 += f2[i];
    F3(i, 0, n)
    { // gn i gj n-i
        if (i != 0)
        {
            sum2 -= f2[n - i + 1];
            sum1 += f1[i];
        }
        ans = max(ans, sum1 + sum2);
    }
    cout << ans << endl;
    return 0;
}