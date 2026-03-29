#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;

    while (tt--)
    {
        ll n, x, y;
        cin >> n >> x >> y;

        vector<ll> a(n);
        ll max_a = 0;
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
            max_a = max(max_a, a[i]);
        }
        if (y == 0)
        {
            cout << max_a << '\n';
            continue;
        }
        ll ans = max_a,total_full = 0;
        for (ll val : a)
        {
            total_full += val / x;
        }

        for (int i = 0; i < n; ++i)
        {
            ll contrib = total_full - (a[i] / x);
            ll current = a[i] + contrib * y;
            ans = max(ans, current);
        }

        cout << ans << '\n';
    }

    return 0;
}