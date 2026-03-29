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
// bool a[2 * maxn];
string s;
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    cin >> s;
    s = s + s;
    int ctu = 0, _max = 0;
    F3(i, 0, 2 * n - 1)
    {
        if (s[i] == '0')
            ctu++;
        else
            ctu = 0;
        _max = max(_max, ctu);
    }
    cout << _max << endl;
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