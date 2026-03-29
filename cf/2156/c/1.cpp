#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
ll a[maxn], bat[maxn], pre[maxn];
/* 定义全局变量 */
void solve()
{
    memset(bat, 0, sizeof(bat));
    ll n, k, _max = -1;
    cin >> n >> k;
    F(n)
    {
        cin >> a[i];
        bat[a[i]]++;
        _max = max(_max, a[i]);
    }
    if (n == 1)
    {
        cout << a[1] << endl;
        return;
    }
    else if (k == n - 1)
    {
        cout << _max << endl;
        return;
    }
    F(200000)
    {
        pre[i] = pre[i - 1] + bat[i];
    }
    sort(a + 1, a + n + 1);
    for (int i = _max; i >= 1; i--)
    {
        // ll ok = pre[200000] - pre[4*i-1] + bat[3*i] + bat[2*i] + bat[i];
        ll ok = bat[i];
        if (2 * i <= 200000)
            ok += bat[2 * i];
        if (3 * i <= 200000)
            ok += bat[3 * i];
        if (4 * i - 1 < 200000)
            ok += pre[200000] - pre[4 * i - 1];
        if (k + ok < n)
            continue;
        cout << i << endl;
        return;
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}