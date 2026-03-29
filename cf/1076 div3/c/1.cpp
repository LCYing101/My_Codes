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
int a[maxn],b[maxn],pre[maxn];
/* 定义全局变量 */
void solve()
{
    int n,q;
    cin >> n >> q;
    
    F(n) cin >> a[i];
    F(n) cin >> b[i];
    // F(n) a[i] = max(a[i],b[i]);
    int _max = 0;
    rof(i,n,1){
        _max = max(_max,max(a[i],b[i]));
        a[i] = _max;
    }
    F(n) pre[i] = pre[i-1] + a[i];
    int l,r;
    F(q){
        cin >> l >> r;
        cout << pre[r] - pre[l-1] << ' ';
    }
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