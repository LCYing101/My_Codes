#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    b %= m, a %= n;
    if(a == 1 && b == 1){
        cout << "YES\n";
        return;
    }
    if(a == 0 || b == 0){
        cout << "NO\n";
        return;
    }
    // 对任意的 2 <= i <= n 存在k 1+a*k == i (mod n)
    //         2 <= i <= m       1+b*k == i (mod m)
    // (1,1) -> (i,j)  存在k 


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