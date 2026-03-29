#include <bits/stdc++.h>
using namespace std;
using P = pair<int,int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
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
    P a[105];
    int n;
    cin >> n;
    F(n) cin >> a[i].first,a[i].second=i%2;
    sort(a+1,a+n+1);
    // F(n) cout << a[i].first << ' ';
    // cout << '\n';
    F3(i,1,n-1){
        if(a[i].second == a[i+1].second){
            cout << "NO" <<'\n';
            return;
        }
    }
    cout << "YES" <<'\n';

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