#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
int a[maxn], bat[maxn]; // 最多1e5的双排列
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n + 1)
    bat[i] = 0;
    F(n)
    {
        cin >> a[i];
        if (a[i] <= n / 2)
            bat[a[i]]++;
    }
    int ans = 0, now = 1;
    int crt = 1;
    while (bat[crt] >= 2 && crt <= n)
    {
        now *= bat[crt] * (bat[crt] - 1) / 2, now %= MOD;
        ans += now, ans %= MOD;
        crt++;
    }
    cout << (ans + MOD) % MOD << endl;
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