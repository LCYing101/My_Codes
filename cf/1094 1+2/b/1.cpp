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
    VI a(n + 1), x(m + 1);
    int odd_cnt = 0, even_cnt = 0;
    int sum = 0;
    F(n) cin >> a[i], sum += a[i];
    VI odd, even;
    F(n)
    {
        if (i % 2)
            odd.push_back(a[i]);
        else
            even.push_back(a[i]);
    }
    sort(odd.begin(), odd.end(), greater<int>());
    sort(even.begin(), even.end(), greater<int>());
    F(m)
    {
        cin >> x[i];
        if (x[i] % 2)
            odd_cnt++;
        else
            even_cnt++;
    }
    if (odd_cnt > odd.size())
        odd_cnt = odd.size();
    if (even_cnt > even.size())
        even_cnt = even.size();
    F3(i, 0, odd_cnt - 1)
    if(odd[i] > 0 || i == 0)
    sum -= odd[i];
    F3(i, 0, even_cnt - 1)
    if(even[i] > 0 || i == 0)
    sum -= even[i];
    cout << sum << endl;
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