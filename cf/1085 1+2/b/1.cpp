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

const int maxn = 2e5 + 5;
int a[maxn], d[maxn];
int n, m, l;
/* 定义全局变量 */
bool cmp(int a, int b)
{
    return a > b;
}
void solve()
{
    cin >> n >> m >> l;
    F(n) cin >> a[i], d[i] = 0;
    if (m == 1)
    {
        cout << l - a[n] << endl;
        return;
    }
    // 策略：O(m*l)模拟 每秒在剩余k次闪光时找到第min(k+1,m)名自增
    // 如果k > m-1 min(k+1,m)
    int k = n;
    F3(i, 1, l)
    {
        sort(d + 1, d + m + 1, cmp);
        d[min(k + 1, m)]++;
        if (k > 0 && a[n - k + 1] == i)
        {
            sort(d + 1, d + m + 1, cmp);
            k--;
            d[1] = 0;
        }
    }
    sort(d + 1, d + m + 1, cmp);
    // cout << endl;
    cout << d[1] << endl;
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