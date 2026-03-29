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
ll n, a[105],cnt[105];
/* 定义全局变量 */
void solve()
{
    cin >> n;
    F3(i,0,100) cnt[i] = 0;
    F(n) { cin >> a[i]; cnt[a[i]]++;}
    ll ans = cnt[0];
    F3(i,1,n){
        if(cnt[i] > i) ans+= cnt[i] - i;
        else if(cnt[i] < i) ans += cnt[i];
    }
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