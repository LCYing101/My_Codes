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

const int maxn = 3e5 + 5;
int a[maxn], rt[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a[i], rt[i] = INF;
    // sort(a + 1, a + n + 1);
    F(n)
    {
        if (a[i] == 1)
        {
            rt[1] = 1;
            continue;
        }
        int cnt = 1;
        for (int k = a[i]; k <= n; k *= a[i], cnt++)
            rt[k] = min(rt[k], cnt);
    }
    F(n)
    {
        if (rt[i] == 1)
            continue;
        F3(j, 2, sqrt(i))
        {
            if (i / j * j != i)
                continue;
            if (rt[i / j] != INF && rt[j] != INF)
                rt[i] = min(rt[i], rt[i / j] + rt[j]);
        }
    }
    // 埃氏？
    F3(i, 1, n)
    {
        if (rt[i] == INF)
            cout << -1 << ' ';
        else
            cout << rt[i] << ' ';
        // if (i <= a[1])
        // {
        //     if (i != a[1])
        //         cout << -1 << ' ';
        //     else
        //         cout << 1 << ' ';
        //     continue;
        // }
    }
    cout << '\n';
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