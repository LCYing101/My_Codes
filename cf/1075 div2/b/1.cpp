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

const int maxn = 1e5 + 5;
int a[maxn], b[maxn], c[maxn], ta[maxn];
/* 定义全局变量 */
void solve()
{
    int n, x, cnt = 0,_max = -1;
    bool flag = 0;
    cin >> n >> x;
    F(n)
    {
        cin >> a[i] >> b[i] >> c[i];
        if (a[i] * b[i] > c[i])
            flag = 1;
        cnt += a[i] * (b[i] - 1);
        _max = max(_max,a[i]*b[i]-c[i]);
    }
    if (cnt >= x)
    {
        cout << 0 << endl;
        return;
    }
    if (!flag)
    {
        cout << -1 << endl;
        return;
    }
    int ret = x - cnt;
    if(ret%_max == 0)
    cout << ret/_max << endl;
    else cout << ret/_max + 1 << endl;
    // cout << (ret+_max-1)/_max << endl;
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