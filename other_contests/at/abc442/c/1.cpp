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

/* 定义全局变量 */
void solve()
{
    int n,m;
    cin >> n >> m;
    vector<vector<int>> a(n+1);
    int u,v;
    F(m){
        cin >> u >> v;
        a[u].emplace_back(v),a[v].emplace_back(u);
    }
    F3(i,1,n){
        int rm = n - 1 - a[i].size();
        if(rm < 3){
            cout << 0 << ' ';
        }
        else{
            cout << rm*(rm-1)*(rm-2)/6 << ' ';
        }
    }
    cout << '\n';
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}