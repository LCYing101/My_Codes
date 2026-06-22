#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll,ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u,v) make_pair(u,v)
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

/* 定义全局变量 */
void solve()
{
    int n,k;
    cin >> n >> k;
    VI a(n+1),p(k+1);
    F(n) cin >> a[i];
    F(k) cin >> p[i];
    // 1 ~ p[1]-1 p[1]+1 ~ n
    // a[p[1]]
    int x = a[p[1]];
    int l = 0,r = 0;
    rof(i,p[1]-1,1){
        if(a[i] != a[i+1]) l++;
    }
    F3(i,p[1]+1,n)
    {
        if(a[i] != a[i-1]) r++;
    }
    int ans = max(l,r);
    if(ans%2) ans++;
    cout << ans << endl;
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