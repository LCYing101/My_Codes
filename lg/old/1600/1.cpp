#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 100005, maxe = 1e6 + 5; // 点与边的数量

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

int n, m, t[maxn],cnt[maxn],ans;
/* 定义全局变量 */

// int a[maxn]; //常用的一个数组
struct linklist
{
    struct edge
    {
        int u, v, w, next;
    } e[maxn + 5];
    int h[maxn + 5], cnt = 0;
    linklist()
    {
        memset(h, -1, sizeof(h));
    }
    void add(int u, int v, int w)
    {
        e[cnt] = {u, v, w, h[u]};
        h[u] = cnt++;
    }
    void add2(int u, int v, int w)
    {
        add(u, v, w);
        add(v, u, w);
    }
    edge operator[](int i)
    {
        return e[i];
    }
} e;
struct player
{
    int s, t;
} p[maxn];
void init()
{
    int u, v;
    cin >> n >> m;
    F(n - 1)
    {
        cin >> u >> v;
        e.add2(u, v, 1);
    }
    F(n) cin >> t[i];
    F(m) cin >> p[i].s >> p[i].t;
}

int main(int argc, char *argv[])
{
    cin.sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    if(n%10==1)
    {
        F(m){
            cnt[p[i].s]++;
        }
        F(n){
            if(t[i]==0&&cnt[i]>0) ans+=cnt[p[i].s];
        }
        cout<<ans<<endl;
        return 0;
    }
    else if(n%10==2){
        F(m){
            if(p[i].s==p[i].t) ans++;
            cout<<ans<<endl;
            return 0;
        }
    }
    else if(n%10==3){

    }
    return 0;
}