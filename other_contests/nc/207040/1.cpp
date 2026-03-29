#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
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
int n, tot, d[maxn];
/* 定义全局变量 */
void solve()
{
    cin >> n;
    F(n) cin >> d[i], tot += d[i];
    // tot/2
    F3(i, n + 1, 2 * n)
    d[i] = d[i - n];
    int l = 1,crt = 0,ans = 0;
    F3(r, 1, 2*n)
    {
        crt += d[r];
        while(crt > tot/2) crt -= d[l++];
        ans = max(ans , crt);
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}