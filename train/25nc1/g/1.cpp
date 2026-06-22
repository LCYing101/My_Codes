#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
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

/* 定义全局变量 */
void solve()
{
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    string t;
    int a;
    while (q--)
    {
        cin >> t >> a;
        int sz = t.size();
        // t[0] ~ s[a-1]
        int ans = 0;
        int crt = 0, ptr = 0;
        while (ptr < sz)
        {
            if (t[ptr] == s[ptr + a - 1])
            {
                crt++;
                ptr++;
            }
            else
            {
                if (crt)
                    ans += crt * (crt + 1) / 2;
                crt = 0;
                ptr++;
            }
        }
        if (crt)
            ans += crt * (crt + 1) / 2, crt = 0;
        cout << ans << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}