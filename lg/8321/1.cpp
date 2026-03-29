#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 5e3 + 5;
int f[2 * maxn][2 * maxn];
/* 定义全局变量 */
bool cmp(P a, P b)
{
    return a.first > b.first;
}
ll qpow(ll a, ll n, ll _mod)
{ // 快速幂 __int128 is allowed!
    ll base = a;
    ll ret = 1;
    for (; n; n = n >> 1)
    {
        if (n & 1)                   // 取最低位
            ret = ret * base % _mod; // 是1就乘
        base = base * base % _mod;   // base增增
    }
    return ret;
}
void solve()
{
    int n;
    cin >> n;
    vector<P> c(1);
    vector<int> redp(2 * n + 5, 0);
    int tmp;
    F(n)
    {
        cin >> tmp;
        c.emplace_back(P(tmp, 1)); // 1 A red   0 B blue
    }
    F(n)
    {
        cin >> tmp;
        c.emplace_back(P(tmp, 0));
    }
    sort(c.begin() + 1, c.end(), cmp);
    redp[1] = c[1].second;
    F3(i, 1, 2 * n)
        redp[i] = redp[i - 1] + c[i].second;

    f[0][0] = 1;
    F3(i, 1, 2 * n)
    {
        F3(aa, 0, redp[i])
        {
            int b = i - aa - 2 * (redp[i] - aa);
            if (b < 0)
            {
                f[i % 2][aa] = 0;
                continue;
            }
            if (c[i].second)
            {
                // red
                f[i % 2][aa] = (f[(i + 1) % 2][aa - 1] + f[(i + 1) % 2][aa] * c[i].first % MOD * (b + 1) % MOD) % MOD;
            }
            else
            {
                // blue
                f[i % 2][aa] = (f[(i + 1) % 2][aa] + f[(i + 1) % 2][aa + 1] * c[i].first % MOD * (aa + 1) % MOD) % MOD;
            }
        }
    }

    int tt = 1;
    F(n)
    tt = tt * i % MOD;
    cout << (f[0][0] * qpow(tt, MOD - 2, MOD) + MOD) % MOD << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}