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
int a[maxn], odd[maxn], even[maxn], pre[maxn];
/* 定义全局变量 */
bool cmp(int a, int b)
{
    return a > b;
}
void solve()
{
    int n;
    cin >> n;
    odd[0] = even[0] = 0;
    F(n)
    {
        cin >> a[i];
        if (a[i] % 2)
            odd[++odd[0]] = a[i];
        else
            even[++even[0]] = a[i];
    }
    if (!odd[0]) // 没有奇数
    {
        F(n) cout << "0 ";
        cout << endl;
        return;
    }
    sort(odd + 1, odd + odd[0] + 1, cmp);
    sort(even + 1, even + even[0] + 1, cmp);
    pre[1] = even[1];
    F3(i, 2, even[0])
    pre[i] = pre[i - 1] + even[i];
    //deal
    vector<int> kk;
    // i = 1
    kk.emplace_back(0), kk.emplace_back(odd[1]);
    F3(k, 2, n - 1)
    {
        int i = k - 1, ans = odd[1];
        // 1 odd multi even
        if (i <= even[0])
        {
            ans += pre[i];
            kk.emplace_back(ans);
            continue;
        }
        else
        {
            ans += pre[even[0]];
            i -= even[0];
        }
        // conceal odds
        if (i == min(i&(~1LL), (odd[0] - 1)&(~1LL)))
            kk.emplace_back(ans);
        else
            kk.emplace_back(kk[even[0]]);
    }
    // k = n
    kk.emplace_back(odd[0] % 2 ? odd[1] + pre[even[0]] : 0);

    F(n) cout << kk[i] << ' ';
    cout << endl;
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