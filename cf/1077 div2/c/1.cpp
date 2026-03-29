#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n), b(n), c;
    F3(i, 0, n - 1)
        cin >> a[i],
        b[i] = a[i];
    sort(b.begin(), b.end());
    F3(i, 0, n - 1)
    {
        if (b[i] != a[i])
            c.emplace_back(b[i]);
    }
    if (c.empty())
    {
        cout << -1 << endl;
        return;
    }
    int sz = c.size(), _min = INF;
    // 对中间的i 满足k<= max(c[i]-c[0],c[sz-1]-c[i])
    for (int i = 0; i <= sz - 1; i++)
    {
        _min = min(_min,max(c[i]-b[0],b[n-1]-c[i]));
    }
    cout << _min << endl;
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