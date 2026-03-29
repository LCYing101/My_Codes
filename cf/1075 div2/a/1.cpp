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
int a[105];
/* 定义全局变量 */
void solve()
{
    int n,h,l;
    cin >> n >> h >> l;
    F(n) cin >> a[i];
    // p = n/2
    sort(a+1,a+n+1);
    int pt=n+1;
    F3(i,1,n){
        if(a[i] > max(h,l)){
            pt = i;
            break;
        }
    }
    //1 ~ pt-1  a[i] <= max(h,l)
    n = pt-1;
    // if(h == l){
    //     cout << n/2 << '\n';
    //     return;
    // }
    int cnt = 0;
    F(n) if(a[i] > min(h,l)) cnt++;
    if(n-cnt <= cnt) cout << n-cnt << endl;
    else if(n-cnt > cnt){
        cout << cnt + (n-2*cnt)/2 << endl;
    }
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