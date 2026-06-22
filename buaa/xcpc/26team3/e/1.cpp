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
    int n, k, p;
    cin >> n >> k >> p;
    VI c(n + 1), w(n + 1);
    F(n) cin >> c[i] >> w[i];
    if (p % c[1])
    {
        cout << -1 << endl;
        return;
    }
    int cnt = p / c[1], tmp = c[1];
    F3(i, 1, n)
    c[i] /= c[1];

    // 转化成要cnt元 每个货币面额为c[i]
    vector<P> crt_coin(n + 1); // 首项是重量以排序
    F(n)
    {
        crt_coin[i].second = c[i], crt_coin[i].first = w[i];
    }
    sort(crt_coin.begin() + 1, crt_coin.end());

    // 考虑最小值 就是尽量从前面i种k枚中凑齐cnt元
    // cnt可能非常大 而且第一种一定是1元 说明一定能凑齐 考虑k枚限制
    // 
    F3(i, 1, n)
    {

    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}