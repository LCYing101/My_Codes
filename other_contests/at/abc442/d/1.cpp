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
int a[maxn],pre[maxn];
/* 定义全局变量 */
void solve()
{
    int n,q;
    cin >> n >> q;
    F(n) cin >> a[i],pre[i] = pre[i-1] + a[i];
    int opt,x,l,r;
    F(q){
        cin >> opt;
        if(opt == 1){
            cin >> x;
            pre[x] = pre[x] - a[x] + a[x+1];
            swap(a[x],a[x+1]);
        }
        else{
            cin >> l >> r;
            cout << pre[r] - pre[l-1] << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}