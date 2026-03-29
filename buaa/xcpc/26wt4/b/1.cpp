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

const int maxn = 5e5 + 5;
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    if(n%2){
        for(int i=1;i<=n;i+=2)
        cout << i << ' ';
        for(int i=n-2;i>=1;i-=2)
        cout << i << ' ';
        for(int i=2;i<=n;i+=2)
        cout << i << ' ';
        for(int i=n-1;i>=2;i-=2)
        cout << i << ' ';
        cout << n << endl;
    }
    else{
        for(int i = 1;i<=n;i+=2)
        cout << i << ' ';
        for(int i = n-1;i>=1;i-=2)
        cout << i << ' ';
        for(int i = 2;i<=n;i+=2)
        cout << i << ' ';
        for(int i=n-2;i>=2;i-=2)
        cout << i << ' ';
        cout << n << endl;
    }
    // n--;
    // for (int i = 1; i <= n; i += 2)
    //     cout << i << ' ';
    // bool even = !(n % 2);
    // for (int i = n - even; i >= 1; i -= 2)
    //     cout << i << ' ';

    // for (int i = 2; i <= n; i += 2)
    //     cout << i << ' ';
    // for (int i = n - !even; i >= 2; i -= 2)
    //     cout << i << ' ';
    // cout << n + 1 << ' ' << n + 1 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}