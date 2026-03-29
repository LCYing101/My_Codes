#include <bits/stdc++.h>
using namespace std;
using P = pair<int,int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
int p[105];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    int cnt = 1;
    for(int i=n;i>=1;i-=2,cnt++){
        p[i] = n+1-cnt;
        p[i-1] = cnt;
    }
    F(n) cout << p[i] << ' ';
    cout << endl;
    // cnt = 0;
    // for(int i=n-1;i>=1;i-=2,cnt++){
    //     p[i] = cnt;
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