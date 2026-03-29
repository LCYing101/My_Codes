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
/* 定义全局变量 */
ll a[maxn], b[maxn];
void solve()
{
    ll n;
    cin >> n;
    ll sum = 0;
    F(n) cin >> a[i], sum ^= a[i];
    F(n) cin >> b[i], sum ^= b[i];
    if (!sum)
    {
        cout << "Tie" << endl;
        return;
    }
    ll cnt = 0;
    while (sum >> cnt > 0)
    {
        cnt++;
    }
    // 1<<(cnt-1)是最高位的1
    // 1 000000... cnt-1 个0
    bool is_A;
    F(n)
    {
        // cout << "i=" << i << endl;
        // cout << ((a[i] >> (cnt - 1)) & 1) <<"  "<<((b[i] >> (cnt - 1)) & 1) << endl;
        if (((a[i] >> (cnt - 1)) & 1) != ((b[i] >> (cnt - 1)) & 1))
        {
            // cout << "i=" << i << endl;
            if (i % 2)
                is_A = 1;
            else
                is_A = 0;
        }
    }
    if (is_A)
    {
        cout << "Ajisai" << endl;
    }
    else
    {
        cout << "Mai" << endl;
    }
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