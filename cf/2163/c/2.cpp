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
int a[3][maxn], n;
int prel[maxn], prer[maxn], sufl[maxn], sufr[maxn];
/* 定义全局变量 */
bool check(int l, int r) // check if f(l,r) is good
{                        // binary search l ~ r
    int ans1 = 0, ans2 = 0;
    int ll = 1, rr = n, mid;
    while (ll <= rr)
    {
        mid = mid(ll, rr);
        if (prel[mid] >= l && prer[mid] <= r)
            ll = mid + 1, ans1 = mid;
        else
            rr = mid - 1;
    }
    ll = 1, rr = n;
    while (ll <= rr)
    {
        mid = mid(ll, rr);
        if (sufl[mid] >= l && sufr[mid] <= r)
            rr = mid - 1, ans2 = mid;
        else
            ll = mid + 1;
    }
    if (ans1 > 0 && ans1 <= n && ans2 > 0 && ans2 <= n)
        return ans1 >= ans2;
    return 0;
}
void solve()
{
    cin >> n;
    F(2) F3(j, 1, n) cin >> a[i][j];
    prel[1] = prer[1] = a[1][1];
    sufl[n] = sufr[n] = a[2][n];
    F3(i, 2, n)
    prel[i] = min(a[1][i], prel[i - 1]),
    prer[i] = max(a[1][i], prer[i - 1]);
    rof(i, n - 1, 1) sufl[i] = min(a[2][i], sufl[i + 1]),
                     sufr[i] = max(a[2][i], sufr[i + 1]);
    // F3(i, 1, n)
    // printf("prel[%d]=%d prer[%d]=%d\n", i, prel[i], i, prer[i]);
    int l = 1, r = 1;
    ll ans = 0;
    while (r <= 2 * n && l <= 2 * n)
    {
        while (!check(l, r) && r <= 2 * n)
        {
            r++;
        }
        if (r == 2 * n + 1)
            break;
        ans += 2 * n - r + 1;
        ++l;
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