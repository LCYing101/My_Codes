#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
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
    int p, q;
    cin >> p >> q;
    if (3 * p - 2 * q < 0 || q - p <= 0) // 凑不成k
    {
        cout << "Alice\n";
        return;
    }
    cout << "Bob\n";
    // if(3*p==2*q){
    //     cout << "Bob\n";
    //     return;
    // }
    // if(p == q){
    //     cout << "Alice\n";
    //     return;
    // }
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