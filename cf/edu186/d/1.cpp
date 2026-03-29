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
const int maxn = 2e5 + 5;
int a[100], C[100][100], jc[100];
/* 定义全局变量 */
void solve()
{
    int n, sum = 0;
    cin >> n;
    if (n == 1)
    {
        cin >> n;
        cin >> n;
        cout << 1 << '\n';
        return;
    }
    F3(i, 0, n)
    cin >> a[i],
        sum += a[i];
    sort(a + 1, a + n + 1);

    int _min = a[1];
    F3(i, 1, n)
    a[i] -= _min;
    // a[0] 0 ... a[n]
    //
    int ttt = 0;
    F3(i, 1, n)
    if (a[i] <= a[n] - 1)
        ttt += (a[n] - 1) - a[i];
    if (ttt > a[0])
    {
        cout << 0 << '\n';
        return;
    }
    //
    int cnt = 0;
    F3(i, 1, n)
    {
        if (a[i] == a[n])
        {
            a[i] = 1;
            cnt++;
            continue;
        }
        a[0] -= (a[n] - 1 - a[i]);
        a[i] = 0;
    }
    // a[0] %= n;
    if (a[0] >= n - cnt)
    {
        cout << jc[n] << '\n';
    }
    else
    {
        cout << (C[n - cnt][a[0]] * jc[n - cnt - a[0]]%MOD) * jc[cnt + a[0]] % MOD << '\n';
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    jc[0] = 1;
    F3(i, 1, 60)
    jc[i] = (jc[i - 1] * i) % MOD;
    for (int i = 0; i < 60; i++)
    {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++)
        {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}