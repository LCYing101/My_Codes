#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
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

const int maxn = 5e5 + 5;
int _tm[maxn];
/* 定义全局变量 */
bool cmp(P &a, P &b)
{
    return a.first > b.first;
}
void solve()
{
    P p[1000]; // 扣钱 完成期限
    int m, n;
    cin >> m >> n;
    F(n) cin >> p[i].second;
    F(n) cin >> p[i].first;
    sort(p + 1, p + n + 1, cmp);
    F3(i, 1, n)
    {
        int ptr = p[i].second;
        while (_tm[ptr] && ptr > 0)
            ptr--;
        if (ptr)
            _tm[ptr] = 1;
        else
            m -= p[i].first;
    }
    cout << m << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}