#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
void solve()
{
    ll n,a;
    cin >> n >> a;
    ll tmp,cnt = 0;
    bool flag = 0;
    F(n){
        cin >> tmp;
        if(flag) continue;
        if(tmp<a) cnt++;
        else if(tmp>a){
            if(cnt<n-i+1){
                cout << a+1 << endl;
                flag = 1;
            }
            else {
                cout << a-1 << endl;
                flag = 1;
            }
        }
    }
    if(!flag) cout << a-1 << endl;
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