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
    int n;
    string s, t;
    cin >> n >> s >> t;
    s = "*" + s, t = "*" + t;
    int ptr = 1;
    vector<P> itv;
    while (ptr <= n)
    {
        if (s[ptr] == t[ptr])
        {
            ptr++;
            continue;
        }
        else
        {
            P p;
            p.first = ptr;
            while (s[ptr] != t[ptr] && ptr <= n)
                ptr++;
            p.second = ptr - 1;
            itv.push_back(p);
        }
    }
    if (itv.empty())
    {
        cout << n * (n + 1) / 2 << endl;
        return;
    }
    if (itv.size() >= 3)
    {
        cout << 0 << endl;
        return;
    }
    if (itv.size() == 1)
    {
        int l = itv[0].first, r = itv[0].second;
        // 2*((n-r)+(l-1)+(r-l))
        cout << (n - 1) * 2LL << endl;
        return;
    }
    // 两段区间 [1,l1-1],[l1,r1],[r1+1,l2-1],[l2,r2],[r2+1,n]
    cout << 6 << endl;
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