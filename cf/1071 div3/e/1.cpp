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
int p[maxn], a[maxn], b[maxn];
/* 定义全局变量 */
void solve()
{
    int n, x, y, cta = 0, ctb = 0, ava = 0, avb = 0, sum = 0;
    string s = "";
    cin >> n >> x >> y;
    cin >> s;
    s = "." + s;
    F(n)
    {
        cin >> p[i];
        sum += p[i];
    }
    if (sum > x + y)
    {
        cout << "NO\n";
        return;
    }
    if (s == "." + string(n, '0') || s == "." + string(n, '1'))
    {
        if (s == "." + string(n, '1'))
        {
            swap(x, y);
        }

        ll x_need = 0;
        for (int i = 1; i <= n; i++)
        {
            x_need += p[i] / 2 + 1;
        }

        if (x < x_need || x < y + n)
        {
            cout << "NO\n";
        }
        else
        {
            cout << "YES\n";
        }

        return;
    }

    ll x_need = 0, y_need = 0;
    for (int i = 1; i <= n; i++)
    {
        if (s[i] == '0')
        {
            x_need += p[i] / 2 + 1;
        }
        else
        {
            y_need += p[i] / 2 + 1;
        }
    }
    if (x >= x_need && y >= y_need)
        cout << "YES\n";
    else
        cout << "NO\n";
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