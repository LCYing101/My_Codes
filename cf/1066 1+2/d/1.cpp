#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
int a[maxn], pre[maxn], suf[maxn], pre2[maxn], suf2[maxn];
/* 定义全局变量 */
ll _min(ll a,ll b,ll c){
    if(a<b&&a<c) return a;
    else if(b<a&&b<c) return b;
    else return c;
}
void solve()
{
    int n, l, r;
    cin >> n >> l >> r;
    F(n) cin >> a[i];
    sort(a + 1, a + n + 1);
    // F(n) printf("a[%d]=%lld\n",i,a[i]);
    F3(i, 1, n)
    pre[i] = pre[i - 1] + l - a[i];
    F3(i, 1, n)
    pre2[i] = pre2[i - 1] + r - a[i];

    suf[n + 1] = 0;
    rof(i, n, 1)
        suf[i] = suf[i + 1] + a[i] - l;

    suf2[n + 1] = 0;
    rof(i, n, 1)
        suf2[i] = suf2[i + 1] + a[i] - r;

    ll ans = 0x7f7f7f7f, tmp1, tmp2;
    F3(j, 0, n - 1)
    {
        tmp1 = max(pre[j] + suf[j + 1], pre2[j] + suf2[j + 1]);
        tmp2 = max(pre[j] + suf[j + 2], pre2[j] + suf2[j + 2]);

        ans = _min(tmp1, tmp2, ans);
    } // 1 2,1 3,...,n-2 n-1,n-2 n
    ans = _min(ans, pre2[n], pre[n]);
    cout << ans << endl;
    // n n+1
    //  a[1 ~ j]赌大 a[j+1 ~ n]赌小
    //  pre[i] -> sigma{l-a[i]}  ans += pre[j]-(pre[n]-pre[j]);
    //  suf[i] -> sigma{a[i]-r}  ans += suf[j]-(suf[1]-suf[j]);
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}