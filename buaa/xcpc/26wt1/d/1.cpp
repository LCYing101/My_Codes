#include <bits/stdc++.h>
using namespace std;
using P = pair<long long, long long>;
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
int a[maxn], b[maxn];
P c[maxn];
/* 定义全局变量 */
bool cmp(const P a, const P b)
{
    return a.first > b.first;
}
void solve()
{
    int n, k, sum = 0;
    cin >> n >> k;
    F(n) cin >> a[i];
    F(n) cin >> b[i], sum += abs(a[i] - b[i]);
    F(n)
    c[i].first = min(a[i], b[i]),
    c[i].second = max(a[i], b[i]);
    sort(c + 1, c + n + 1);
    bool flag = 1;
    int _min = INF;
    F3(i, 2, n)
    {
        if (c[i].first < c[i - 1].second)
            flag = 0;
        _min = min(_min, c[i].first - c[i - 1].second);
    }
    if (!flag)
    {
        cout << sum << endl;
        return;
    }
    else
    {
        cout << sum + 2LL*_min << endl;
        return;
    }
    // 找到一对就行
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