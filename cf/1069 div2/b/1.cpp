#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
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

const int maxn = 4e5 + 5;
int gz[] = {1, 2, 4, 3}, a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, l, r;
    cin >> n >> l >> r;
    int crt = 0, k_l = 0;
    F3(i, 1, r - 1)
    {
        a[i] = i ^ crt, crt ^= a[i];
        if (i >= l)
            k_l ^= a[i];
    }

    a[r] = k_l, crt ^= a[r];

    F3(i, r + 1, n)
    a[i] = i ^ crt, crt ^= a[i];

    F(n) cout << a[i] << ' ';
    cout << endl;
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