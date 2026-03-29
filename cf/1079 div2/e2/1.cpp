#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9

typedef long long ll;
map<ll, vector<int>> cache;
vector<int> ask(ll k)
{
    if (k <= 0)
        return {};
    if (cache.count(k))
        return cache[k];
    cout << "? " << k << endl
         << flush;
    int q;
    cin >> q;
    if (q == -1)
        exit(0);
    if (q == 0)
        return cache[k] = {};
    vector<int> path(q);
    for (int i = 0; i < q; ++i)
        cin >> path[i];
    return cache[k] = path;
}

void solve()
{
    int n;
    cin >> n;
    cache.clear();
    vector<vector<int>> a(n + 1);
    // cout << "? " << 2 << endl << flush;
    int crt = 1;
    F3(i, 1, n)
    {
        while (1)
        {
            vector<int> tmp = ask(crt + 1);
            if (tmp.size() == 1)
                break;
        }
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}