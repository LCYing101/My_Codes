#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
ll a[200005];
void solve()
{
    ll n;
    cin >> n;
    F(n)
    {
        cin >> a[i];
        if (i != 1 && i != n && a[i] == -1)
            a[i] = 0;
    }
    if (a[1] == -1 && a[n] == -1)
    {
        a[1]=a[n]=0;
        cout << 0 << endl;
        F(n) cout << a[i]<<' ';
        cout << endl;
    }
    else if(a[1]==-1){
        a[1]=a[n];
        cout << 0 << endl;
        F(n) cout << a[i] << ' ';
        cout << endl;
    }
    else if(a[n]==-1){
        a[n] = a[1];
        cout << 0 << endl;
        F(n) cout << a[i] << ' ';
        cout << endl;
    }
    else{
        // cout << a[n] <<' '<<a[1]<<endl;
        cout << abs((a[n]-a[1])) << endl;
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