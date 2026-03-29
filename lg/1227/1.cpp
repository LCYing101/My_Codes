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
#define eps 1e-3
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    P p[maxn];
    F(n) cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1);
    double tx = (double)(p[1].first + p[n].first) / 2.0, ty = (double)(p[1].second + p[n].second) / 2.0;
    F3(i, 2, (n + 1) / 2)
    {
        double crtx = (double)(p[i].first + p[n - i + 1].first) / 2.0, crty = (double)(p[i].second + p[n - i + 1].second) / 2.0;
        if (fabs(tx - crtx) > eps || fabs(ty - crty) > eps)
        {
            cout << "This is a dangerous situation!\n";
            return;
        }
    }
    cout << fixed << setprecision(1) << "V.I.P. should stay at ("
         << tx << ',' << ty << ").\n";
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}