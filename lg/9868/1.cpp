#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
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
    int n, m;
    cin >> n >> m;
    if (n == 1)
    {
        string s;
        cin >> s;
        cout << 1 << endl;
        return;
    }
    vector<string> s(n + 1);
    vector<pair<string, int>> cmp(n + 1);
    F(n) cin >> s[i], cmp[i].first = s[i], cmp[i].second = i;
    F(n)
    sort(cmp[i].first.begin(), cmp[i].first.end(), std::greater<char>()),
        sort(s[i].begin(), s[i].end());
    sort(cmp.begin() + 1, cmp.end());
    VI a(n + 1);
    F3(i, 1, n)
    {
        if (cmp[1].second == i)
            a[i] = cmp[2].first > s[i];
        else
            a[i] = cmp[1].first > s[i];
    }
    F(n) cout << a[i];
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();
    return 0;
}