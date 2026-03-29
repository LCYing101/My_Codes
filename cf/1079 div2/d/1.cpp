#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    ll ans = 0;
    int B = sqrt(n); // 阈值

    // --- a[i] <= B ---
    // 枚举 a[i]
    for (int x = 1; x <= B; ++x)
    {
        // 枚举 j
        for (int j = 1; j <= n; ++j)
        {
            // i = j - a[i] * a[j]
            ll product = x * a[j];

            // i >= 1
            if (product < j)
            {
                int i = j - product;
                if (a[i] == x)
                    ans++;
            }
        }
    }

    // --- a[i] > B ---
    // 枚举 i
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] > B)
        {
            // 枚举 a[j]
            // j = i + a[i] * a[j](k)
            for (int k = 1;; ++k)
            {
                ll j = i + a[i] * k;
                if (j > n)
                    break;
                if (a[j] == k)
                    ans++;
            }
        }
    }
    cout << ans << endl;
}

signed main()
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