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
bool cmp(P a, P b)
{
    if(a.first != b.first)
    return a.first < b.first;
    return a.second < b.second;
}
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    vector<P> p(n);
    int s, t;
    F3(i, 0, n - 1)
    {
        cin >> s >> t;
        p[i] = make_pair(s, t);
    }
    sort(p.begin(), p.end(), cmp);
    int line = 1, ans = 0;
    for (auto &[L, R] : p)
    {
        line = max(line, L);
        ans += max(R - line + 1, 0LL);
        if(R >= line)
        line = R + 1;
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}