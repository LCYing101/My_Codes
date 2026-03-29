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
const int maxn = 4e5 + 5;
int a[maxn], cnt[maxn];
/* 定义全局变量 */

void solve()
{
    int n, ans = 0, cnt_odd = 0, cnt_re = 0, cnt_fe = 0;
    cin >> n;
    F(2 * n)
    cnt[i] = 0;
    F(2 * n)
    {
        cin >> a[i],
            cnt[a[i]]++;
    }
    F3(i, 1, 2 * n)
    {
        if (!cnt[i])
            continue;
        if (cnt[i] % 2)
            cnt_odd++;
        else if ((cnt[i] / 2) % 2)
            cnt_fe++;
        else
            cnt_re++;
    }
    ans += 2 * cnt_fe, cnt_fe = 0;

    int p0 = cnt_re / 2;
    ans += 4 * p0, cnt_re -= 2 * p0;

    if (cnt_re && cnt_odd >= 2)
        ans += 4, cnt_re = 0, cnt_odd -= 2;
    ans += cnt_odd / 2 * 2, cnt_odd -= cnt_odd % 2;
    // for(int i=1;i<=2*n;i++){
    //     if()
    // }
    // int p = min(cnt_re,cnt_odd/2);
    // ans += 4 * p,cnt_re-=p,cnt_odd-=2*p;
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