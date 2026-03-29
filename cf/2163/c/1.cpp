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
int a1[maxn], a2[maxn];
int prel[maxn], prer[maxn], sufl[maxn], sufr[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a1[i];
    F(n) cin >> a2[i];
    prel[1] = prer[1] = a1[1];
    sufl[n] = sufr[n] = a2[n];
    F3(i, 2, n)
    prel[i] = min(a1[i], prel[i - 1]),
    prer[i] = max(a1[i], prer[i - 1]);
    rof(i, n - 1, 1) sufl[i] = min(a2[i], sufl[i + 1]),
                     sufr[i] = max(a2[i], sufr[i + 1]);
    int ll = a1[1], rr = a2[n];
    long long ans = 0;
    F3(i, 1, n)
    {
        // 从哪拐弯
        int l = min(prel[i], sufl[i]), r = max(prer[i], sufr[i]);
        if (i == 1)
            ll = min(l, ll), rr = max(r, rr), ans += l * (2 * n - r + 1);
        if (l > ll)
            ans += (l - ll) * (2 * n - r + 1), ll = l;
        if (r < rr)
            ans += (rr - r) * l, rr = r;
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