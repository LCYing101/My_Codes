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

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    string s;
    cin >> s;
    int max_cnt = 0, min_cnt = 0;
    F3(i, 0, n - 1)
    {
        if (s[i] == '1')
            max_cnt++;
        else if (i > 0 && i < n - 1 && s[i - 1] == '1' && s[i + 1] == '1')
            max_cnt++, s[i] = '1';
    }
    int ctu = 0;
    min_cnt = max_cnt;
    F3(i, 0, n - 1)
    {
        if (s[i] == '1')
            ctu++;
        if (s[i] == '0')
        {
            min_cnt -= (ctu-1)/2;
            ctu = 0;
        }
    }
    if(ctu) min_cnt -= (ctu-1)/2;
    cout << min_cnt << ' ' << max_cnt << endl;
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