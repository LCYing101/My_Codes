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
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a[i];
    bool flag = 0;
    F3(i,1,n){
        if(a[i] == n+1-i) continue;
        flag = 1;
        F3(j,1,i-1) cout << a[j] << ' ';
        int p=i;
        while(a[p] != n+1-i) p++;
        rof(j,p,i) cout << a[j] << ' ';
        F3(j,p+1,n) cout << a[j] << ' ';
        cout << endl;
        break;
    }
    if(!flag){
        F(n) cout << a[i] << ' ';
        cout << endl;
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