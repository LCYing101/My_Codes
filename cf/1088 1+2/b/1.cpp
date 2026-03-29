#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 676767677
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int x, y;
    cin >> x >> y;
    // x个1 y个-1
    // sum_all = x-y x-y!=0则至多分为x-y组 一定是abs(x-y)的因子 x-y==0每组都是0
    if (x == y)
    {
        cout << 1 << endl;
        F(x) cout << 1 << ' ';
        F(y) cout << -1 << ' ';
        cout << endl;
        return;
    }
    int ret = abs(x-y),cnt=0;
    F3(i,1,ret){
        if(ret%i == 0)
        cnt++;
    }
    cout << cnt << endl;
    F(x) cout << 1 << ' ';
    F(y) cout << -1 << ' ';
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}