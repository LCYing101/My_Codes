#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 0x7fffffff
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
pair<int, char> p[maxn];
int cf[maxn];
map<int, int> m;
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1);
    // F(n) cout << p[i].first << p[i].second << endl;
    F(n)
    {
        if (p[i].second == '.')
        m[p[i].first]++,m[p[i].first+1]--;
        if (p[i].second == '+')
        m[p[i].first-1]--,m[-INF]++;
        if (p[i].second == '-')
        m[p[i].first+1]++,m[INF]--;
    }
    int crt = 0,ans = -INF;
    for(auto x : m){
        crt += x.second;
        ans = max(ans,crt);
    }
    cout << ans << endl;
    // int crt_pos = 1, crt_num = p[1].first;
    // // p[1].first -> 1
    // F3(i, 1, n)
    // {
    //     if (p[i].first == crt_num)
    //         p[i].first = crt_pos;
    //     else
    //         crt_num = p[i].first, p[i].first = ++crt_pos;
    // }
    // F3(i, 1, n) // cf差分需要离散化
    // {
    //     // 特判 cf[0] cf[crt_pos+1] 最小和最大的数
    //     if (p[i].second == '.')
    //         cf[p[i].first]++, cf[p[i].first + 1]--;
    //     if (p[i].second == '+')
    //         cf[p[i].first + 1]++;
    //     if (p[i].second == '-')
    //         cf[0]++, cf[p[i].first]--;
    // }
    // int ans = 0, crt = 0;
    // F3(i, 0, crt_pos + 1)
    // crt += cf[p[i].first], ans = max(ans, cf[p[i].first]);
    // cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();
    return 0;
}