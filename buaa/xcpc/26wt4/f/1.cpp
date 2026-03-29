#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e6 + 5;
int p[maxn];
bool no_prime[maxn];
/* 定义全局变量 */
void solve()
{
    ll n;
    cin >> n;
    p[0] = 1;
    F(maxn - 5)
    p[i] = p[i - 1] * 2 % MOD;
    no_prime[1] = 1;
    F3(i, 2, maxn - 5)
    {
        if (no_prime[i])
            continue;
        for (int j = 2 * i; j <= maxn - 5; j += i)
            no_prime[j] = 1;
    }
    ll ans = 0;
    F3(i, 2, n - 1)
    {
        if (n % i == 0 && !no_prime[i])
            ans = (ans + p[i]) % MOD;
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}